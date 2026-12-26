// Force accepts one native fighter selection. Register the remaining roster
// through the native slot writer without navigating the opponent grid.
#include "kernel_shared.h"
#include "online_2v2.h"
#include "menu_host.h"
#include "tekken_force_stage.h"
#include "tekken_force_pause.h"
#include "classic_boss.h"
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

void TekkenForceBlankScreen(bool on, bool loading = false);          // tekken_force.cpp
void TekkenForcePublishOverlay(uint8_t* base); // tekken_force.cpp
int TekkenForceContinue(uint8_t* base);
void TekkenForceNewRun(int arena);
void TekkenForceReplayChapter(int chapter, bool gate);
void TekkenForceSetDifficulty(tekken_force::Difficulty level);
uint16_t TekkenForceMenuButtons();
bool TekkenForceInBattle(uint8_t* base);
bool TekkenForcePaused(uint8_t* base);
int TekkenForceArena();
int TekkenForceChapter();
int TekkenForceRestartRun(uint8_t* base);
tekken_force::Difficulty TekkenForceDifficulty();

namespace online2v2 {
uint32_t SelectCursor(int side);
uint32_t SelectController();
bool Selecting();
}

namespace {
constexpr uint32_t kGrids = 0x8200C8BCu;          // {table, count} per grid: the character grid is [controller + 76]
constexpr uint32_t kStageGrid = 4;
constexpr int kCombot = 49;                       // the roster's Combot (character grid cell 53)
constexpr int kFirstArena = tekken_force::Stage::firstArena;
constexpr uint16_t kLeft = 0x0004;
constexpr uint16_t kA = 0x1000;

// Cursor object fields (the same ones online_2v2_pick.cpp uses).
constexpr uint32_t kCell = 0x38, kNextState = 316, kWaiting = 324, kSlots = 336, kPicks = 0x154, kTurn = 0x158, kState = 312;
constexpr uint32_t kPicking = 19, kPlayStyleWindow = 2, kCpuIdle = 30;
constexpr uint32_t kPlayerReady = 23, kCpuReady = 39, kStagePicking = 27, kStageReady = 38;
constexpr uint32_t kFirstModel = 348, kLastModel = 404, kBattleArena = 772, kInvalidModel = 139;
// Select controller fields: the stage phase (1: choosing) and the stage cursor.
constexpr uint32_t kStagePhase = 0x138, kStageCursor = 0x12C;

bool TfOn()
{
    static const bool on = [] { const char* e = std::getenv("TTT2_TEKKEN_FORCE"); return e && std::strcmp(e, "1") == 0; }();
    return on;
}

bool Diag()
{
    static const bool on = [] { const char* e = std::getenv("TTT2_TF_SELDIAG"); return e && *e == '1'; }();
    return on;
}

int64_t Ms()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

int GridCell(uint8_t* base, uint32_t grid, uint32_t field, int value)
{
    const uint32_t table = GRead32(base, kGrids + 8 * grid), count = GRead32(base, kGrids + 8 * grid + 4);
    for (uint32_t c = 0; table && c < count && c < 64; ++c)
        if (int32_t(GRead32(base, table + 32 * c + field)) == value) return int(c);
    return -1;
}

enum Phase { kOff, kWindow, kUser, kDifficulty, kRoster, kStage, kDone, kGaveUp };
Phase g_phase = kOff;
tekken_force::DifficultyMenu g_menu;
std::atomic<int> g_choice{-1};
std::atomic<bool> g_pickingRoster{false};
enum class Transfer { Idle, OpenMenu, Confirm, WaitSelect, Pick, ExitConfirm, Leaving };
enum class PauseState { Closed, Menu, Closing, Reset };
PauseState g_pause = PauseState::Closed;
tekken_force::PauseMenu g_pauseMenu;
std::atomic<int> g_pauseChoice{-1};
int64_t g_pauseAt = 0;
Transfer g_transfer = Transfer::Idle;
int g_retainedFighter = -1;
int64_t g_transferAt = 0;
std::atomic<bool> g_transferring{false};
bool g_wasSelecting = false;
int64_t g_pressAt = 0, g_phaseAt = 0;
uint32_t g_leadModel = kInvalidModel;
std::atomic<unsigned> g_costume{0};

void Press(uint16_t buttons)
{
    online2v2::SynthPress(0, buttons, 70, 0);
    g_pressAt = Ms();
}

// The TAG / SOLO window: move the highlight to TAG (the left choice), then confirm it.
int g_tagStep = 0;
void PressTag(uint16_t toward)
{
    if (g_tagStep++ % 2 == 0) Press(toward);
    else Press(kA);
}

void SetPhase(Phase p)
{
    g_phase = p;
    if (p != kDifficulty) g_choice.store(-1);
    g_pickingRoster.store(p >= kDifficulty && p < kDone, std::memory_order_relaxed);
    g_phaseAt = Ms();
    g_tagStep = 0;
    if (Diag()) std::fprintf(stderr, "[tf-select] phase %d\n", int(p));
}

void EndTransfer()
{
    g_transfer = Transfer::Idle;
    g_transferring.store(false);
    g_retainedFighter = -1;
}

void ClosePause()
{
    g_pause = PauseState::Closed;
    g_choice.store(-1);
    g_pauseChoice.store(-1);
}

void PauseFrame(PPCContext& ctx, uint8_t* base, bool selecting)
{
    using tekken_force::PauseAction;
    if (selecting || g_transfer != Transfer::Idle || !TekkenForceInBattle(base))
    {
        if (g_pause != PauseState::Closed) ClosePause();
        return;
    }
    // The frame name alone can outlive the menu. Avoid guest UI calls
    // during combat and require the native pause bit before taking input.
    const bool paused = TekkenForcePaused(base);
    if (!paused && g_pause == PauseState::Closed) return;
    const bool nativeMenu = paused && menu_host::CurrentFrame(ctx,base) == "FramePracticeMenu01";
    const auto now = Ms();
    if (g_pause == PauseState::Closed)
    {
        if (!nativeMenu) return;
        g_pause = PauseState::Menu;
        g_pauseMenu = {};
        g_pauseAt = now;
        g_pauseChoice.store(0);
        if (Diag()) std::fprintf(stderr,"[tf-pause] opened arena=%d level=%u\n",
                                 TekkenForceArena(),unsigned(TekkenForceDifficulty()));
    }
    if (g_pause != PauseState::Menu)
    {
        // The native menu owns the game clock. Wait for its dismissal before
        // using the same checkpoint reset as Back + A in live play.
        if (!paused && now-g_pauseAt > 180)
        {
            if (g_pause == PauseState::Reset)
            {
                online2v2::SynthPress(0,0x0020,240);
                online2v2::SynthPress(0,kA,120,95);
                g_pause = PauseState::Closing;
                g_pauseAt = now + 140;
            }
            else ClosePause();
        }
        else if (now-g_pauseAt > 2000) ClosePause();
        return;
    }
    if (!nativeMenu) { ClosePause(); return; }
    const auto action = g_pauseMenu.Sample(TekkenForceMenuButtons(),TekkenForceDifficulty());
    g_pauseChoice.store(g_pauseMenu.row);
    g_choice.store(g_pauseMenu.editing ? int(g_pauseMenu.picker.selected) : -1);
    if (action == PauseAction::None) return;
    if (Diag()) std::fprintf(stderr,"[tf-pause] action=%d level=%u\n",int(action),
                             unsigned(g_pauseMenu.editing ? g_pauseMenu.picker.selected : TekkenForceDifficulty()));
    const bool restart = action == PauseAction::RetryRun;
    const bool reload = restart && TekkenForceArena() != kFirstArena;
    if (action == PauseAction::CharacterSelect || action == PauseAction::Exit || reload)
    {
        if (reload)
        {
            g_retainedFighter = TekkenForceRestartRun(base);
            if (g_retainedFighter < 0) return;
        }
        const bool exit = action == PauseAction::Exit;
        g_transferring.store(true);
        g_transfer = exit ? Transfer::ExitConfirm : Transfer::Confirm;
        g_transferAt = now;
        TekkenForceBlankScreen(true,reload);
        ClosePause();
        menu_host::ShowFrame(ctx,base,exit ? "FramePracticeMenu01-15" : "FramePracticeMenu01-14");
        return;
    }
    if (restart) TekkenForceRestartRun(base);
    if (action == PauseAction::ChangeDifficulty)
        TekkenForceSetDifficulty(g_pauseMenu.picker.selected);
    g_pause = (restart || action == PauseAction::RetryStage) ? PauseState::Reset : PauseState::Closing;
    g_pauseAt = now;
    // Practice resumes on Start. Leave a neutral sample after the user's
    // own confirm or Start before synthesizing the native resume edge.
    online2v2::SynthPress(0,0x0010,150,100);
}

// Use the native Practice character-select request so the old arena and
// roster unload normally. Never send a confirm to an unrelated dialog.
void TransferFrame(PPCContext& ctx, uint8_t* base, bool selecting)
{
    if (selecting || g_pause != PauseState::Closed) return;
    if (g_transfer == Transfer::Leaving && !TekkenForceInBattle(base))
    {
        EndTransfer();
        TekkenForceBlankScreen(false);
        return;
    }
    if (g_transfer == Transfer::Idle)
    {
        g_retainedFighter = TekkenForceContinue(base);
        if (g_retainedFighter < 0) return;
        g_transferring.store(true);
        TekkenForceBlankScreen(true, true);
        g_transferAt = Ms();
        g_transfer = Transfer::OpenMenu;
        Press(0x0010); // Start
        return;
    }
    if (g_transfer == Transfer::Pick) return;
    if (Ms() - g_transferAt > 25000)
    {
        std::fprintf(stderr, "[tf-run] return to select timed out\n");
        TekkenForceNewRun(kFirstArena);
        EndTransfer();
        TekkenForceBlankScreen(false);
        return;
    }
    const auto frame = menu_host::CurrentFrame(ctx, base);
    if (g_transfer == Transfer::OpenMenu && frame == "FramePracticeMenu01")
    {
        menu_host::ShowFrame(ctx, base, "FramePracticeMenu01-14");
        g_transfer = Transfer::Confirm;
        g_transferAt = Ms();
    }
    else if (((g_transfer == Transfer::Confirm && frame == "FramePracticeMenu01-14") ||
              (g_transfer == Transfer::ExitConfirm && frame == "FramePracticeMenu01-15")) &&
             Ms() - g_transferAt > 450 && menu_host::WindowShowing(ctx, base))
    {
        Press(kA);
        g_transfer = g_transfer == Transfer::ExitConfirm ? Transfer::Leaving : Transfer::WaitSelect;
        g_transferAt = Ms();
    }
}

// The roster stores costume-specific IDs, not grid cells or fighter IDs.
// Resolve each entry before changing either side. The native writer updates
// the slot count, availability mask and the select controller's mirror.
uint32_t FighterModel(PPCContext ctx, uint8_t* base, int fighter, int costume = 0)
{
    if (fighter < 0 || fighter >= 63) return kInvalidModel;
    ctx.r3.s32 = fighter;
    ctx.r4.u64 = costume;
    sub_82276218(ctx, base);
    return ctx.r3.u32;
}

int ModelFighter(PPCContext ctx, uint8_t* base, uint32_t model)
{
    if (model >= kInvalidModel) return -1;
    ctx.r3.u32 = model;
    sub_822762E0(ctx, base); // same lookup used by sub_8227CFC0 for the availability mask
    return ctx.r3.u32 < 63 ? ctx.r3.s32 : -1;
}

void RegisterModel(PPCContext ctx, uint8_t* base, uint32_t side, uint32_t model)
{
    ctx.r3.u64 = side;
    ctx.r4.u64 = model;
    ctx.r5.u64 = 1;
    ctx.r6.u64 = 0;
    sub_8227CFC0(ctx, base);
    GWrite32(base, side + kLastModel, model);
    if (GRead32(base, side + kPicks) == 2) GWrite32(base, side + kTurn, 0);
}

bool RegisterRoster(PPCContext& ctx, uint8_t* base, uint32_t player, uint32_t cpu, uint32_t grid)
{
    if (GRead32(base, player + kState) != kPicking || GRead32(base, player + kSlots) != 2 ||
        GRead32(base, player + kPicks) != 1 || GRead32(base, player + kTurn) != 1 ||
        GRead32(base, cpu + kState) != kCpuIdle || GRead32(base, cpu + kPicks) != 0) return false;
    // The cursor may already be on the next pick (or the random cell).
    // Resolve the committed model instead, including a retained selection.
    const uint32_t model = GRead32(base, player + kFirstModel);
    const int fighter = ModelFighter(ctx, base, model);
    if (grid >= kStageGrid || fighter < 0) return false;
    int costume = 0;
    for (int i = 0; i < 4; ++i)
        if (FighterModel(ctx, base, fighter, i) == model) { costume = i; break; }
    const int chapter = TekkenForceChapter();
    auto route = tekken_force::classic::RouteBoss(fighter, chapter, costume);
    auto resolve = [&]() {
        if (route.fighter < 0 || GridCell(base, grid, 0, route.fighter) < 0) return kInvalidModel;
        const auto candidate = FighterModel(ctx, base, route.fighter, route.costume);
        return ModelFighter(ctx, base, candidate) == route.fighter ? candidate : kInvalidModel;
    };
    uint32_t boss = resolve();
    if (boss == kInvalidModel && chapter >= 0 && chapter < 4)
    {
        route = tekken_force::classic::RouteBoss(9, chapter, costume);
        boss = resolve();
    }
    const auto combot = FighterModel(ctx, base, kCombot);
    if (combot >= kInvalidModel || boss >= kInvalidModel) return false;
    g_leadModel = model;
    g_costume = unsigned(route.costume);
    if (Diag()) std::fprintf(stderr, "[tf-select] fighter=%d stage=%d boss=%d costume=%d\n",
                             fighter, chapter + 1, route.fighter, route.costume + 1);
    RegisterModel(ctx, base, player, combot);
    GWrite32(base, cpu + kWaiting, 0);
    GWrite32(base, cpu + kSlots, 2);
    RegisterModel(ctx, base, cpu, combot);
    RegisterModel(ctx, base, cpu, boss);
    // Same state pair requested by the completed CPU side in sub_8227F108.
    GWrite32(base, cpu + kNextState, kCpuReady);
    GWrite32(base, player + kNextState, kPlayerReady);
    if (Diag()) std::fprintf(stderr, "[tf-select] roster models=%u/%u/%u/%u\n",
        GRead32(base, player+348), GRead32(base, player+352), GRead32(base, cpu+348), GRead32(base, cpu+352));
    return true;
}
}

int TekkenForcePauseChoice() { return g_pauseChoice.load(); }
int TekkenForceDifficultyChoice() { return g_choice.load(); }
bool TekkenForceTransitioning() { return g_transferring.load(); }
bool TekkenForcePickingRoster() { return g_pauseChoice.load() >= 0 || TekkenForceTransitioning() || g_pickingRoster.load(std::memory_order_relaxed); }
unsigned TekkenForceBossCostume() { return g_costume; }

static void UpdateSelection(PPCContext& ctx, uint8_t* base)
{
    const bool selecting = online2v2::Selecting();
    PauseFrame(ctx, base, selecting);
    TransferFrame(ctx, base, selecting);
    if (selecting != g_wasSelecting)
    {
        g_wasSelecting = selecting;
        if (selecting)
        {
            if (g_transfer == Transfer::WaitSelect && g_retainedFighter >= 0)
                g_transfer = Transfer::Pick;
            else
            {
                EndTransfer();
                TekkenForceNewRun(kFirstArena);
            }
            SetPhase(kWindow);
            TekkenForceBlankScreen(true, g_transfer == Transfer::Pick);
        }
        else if (g_phase == kDone)
            EndTransfer();
        else
        {
            // Left the select without starting a match (the player backed out).
            EndTransfer();
            SetPhase(kOff);
            TekkenForceBlankScreen(false);
        }
    }
    if (!selecting) return;
    const uint32_t c = online2v2::SelectController();
    const uint32_t s0 = online2v2::SelectCursor(0), s1 = online2v2::SelectCursor(1);
    if (!c || !s0 || !s1) return;
    const int64_t now = Ms();

    if (Diag())
    {
        static uint32_t last[16] = {};
        const uint32_t cur[16] = { GRead32(base, c + kStagePhase), GRead32(base, c + kStageCursor), GRead32(base, s0 + kState),
                                   GRead32(base, s0 + kCell), GRead32(base, s0 + kPicks), GRead32(base, s0 + kTurn),
                                   GRead32(base, s1 + kState), GRead32(base, s1 + kCell), GRead32(base, s1 + kPicks),
                                   GRead32(base, s1 + kTurn), GRead32(base, s0 + 0x8204), GRead32(base, s1 + 0x8204) };
        if (std::memcmp(cur, last, sizeof(cur)) != 0)
        {
            std::memcpy(last, cur, sizeof(cur));
            std::fprintf(stderr, "[tf-sel] phase=%d stage=%u/%u | s0 st=%u cell=%u picks=%u turn=%u | s1 st=%u cell=%u picks=%u turn=%u\n",
                         int(g_phase), cur[0], cur[1], cur[2], cur[3], cur[4], cur[5], cur[6], cur[7], cur[8], cur[9]);
        }
        static uint32_t lastPicks[2] = {};
        for (int s = 0; s < 2; ++s)
        {
            const uint32_t k = s ? s1 : s0, picks = GRead32(base, k + kPicks);
            if (picks == lastPicks[s]) continue;
            lastPicks[s] = picks;
            std::string line;
            for (uint32_t o = 0x140; o < 0x1C0; o += 4)
            {
                char b[32];
                std::snprintf(b, sizeof(b), " %X=%X", o, GRead32(base, k + o));
                line += b;
            }
            std::fprintf(stderr, "[tf-pick] side %d picks=%u%s\n", s, picks, line.c_str());
        }
    }

    // A pick that has not gone through in 25 s stops the automation: the player finishes the select themself.
    if ((g_phase >= kRoster || g_transfer == Transfer::Pick) && g_phase < kDone && now - g_phaseAt > 25000)
    {
        std::fprintf(stderr, "[tf-select] gave up in phase %d\n", int(g_phase));
        SetPhase(kGaveUp);
        EndTransfer();
        TekkenForceNewRun(kFirstArena);
        TekkenForceBlankScreen(false);
    }

    switch (g_phase)
    {
    case kWindow:
        // The side's TAG / SOLO / PAIR window: TAG is the highlighted choice.
        if (GRead32(base, s0 + kState) == kPicking && GRead32(base, s0 + kPicks) == 0)
        {
            if (g_transfer != Transfer::Pick) TekkenForceBlankScreen(false);
            SetPhase(kUser);
        }
        else if (GRead32(base, s0 + kState) == kPlayStyleWindow && now - g_pressAt > 450)
            PressTag(kLeft);
        break;
    case kUser:
        // Test hook: TTT2_TF_AUTOUSER=<ms> confirms the player's pick by itself after that long.
        if (g_transfer == Transfer::Pick)
        {
            if (GRead32(base, s0 + kState) == kPicking && !GRead32(base, s0 + kPicks))
            {
                // The next arena keeps the fighter without replaying a pick.
                if (GRead32(base, s0 + kSlots) != 2 || g_retainedFighter < 0 || g_retainedFighter >= 63) break;
                const auto model = ModelFighter(ctx, base, g_leadModel) == g_retainedFighter
                    ? g_leadModel : FighterModel(ctx, base, g_retainedFighter);
                if (model >= kInvalidModel) break;
                RegisterModel(ctx, base, s0, model);
            }
        }
        else if (Diag() && std::getenv("TTT2_INPUT_SCRIPT_ONLY") && std::getenv("TTT2_TF_QA_XIAOYU") &&
                 GRead32(base, s0 + kState) == kPicking && !GRead32(base, s0 + kPicks) &&
                 GRead32(base, s0 + kSlots) == 2)
        {
            // Reproduce the Expanded probe's player choice via the native roster writer.
            const auto model = FighterModel(ctx, base, 7);
            if (ModelFighter(ctx, base, model) == 7) RegisterModel(ctx, base, s0, model);
        }
        else if (static const long auto_ms = [] { const char* e = std::getenv("TTT2_TF_AUTOUSER"); return e ? std::atol(e) : 0L; }();
            auto_ms > 0 && now - g_phaseAt > auto_ms && now - g_pressAt > 1500 && GRead32(base, s0 + kPicks) == 0)
            Press(kA);
        if (GRead32(base, s0 + kPicks) >= 1)
        {
            TekkenForceBlankScreen(true, true);
            if (g_transfer == Transfer::Pick)
                SetPhase(kRoster);
            else
            {
                g_menu = {};
                SetPhase(kDifficulty);
                g_choice.store(int(g_menu.selected));
            }
        }
        break;
    case kDifficulty:
        if (g_menu.Sample(TekkenForceMenuButtons()))
        {
            TekkenForceSetDifficulty(g_menu.selected);
            // Isolated controller replays only. Keep regular selection, retries,
            // the roster writer and actual campaign transfers on their usual path.
            if (Diag() && std::getenv("TTT2_INPUT_SCRIPT_ONLY") && std::getenv("TTT2_TF_QA_XIAOYU") &&
                std::getenv("TTT2_TF_GAMEPLAY_TRACE"))
            {
                const char* chapter = std::getenv("TTT2_TF_QA_CHAPTER");
                const char* gate = std::getenv("TTT2_TF_QA_GATE");
                if (chapter && *chapter >= '0' && *chapter <= '4' && !chapter[1])
                    TekkenForceReplayChapter(*chapter - '0', gate && *gate == '1');
            }
            if (Diag()) std::fprintf(stderr, "[tf-select] difficulty=%u\n", unsigned(g_menu.selected));
            SetPhase(kRoster);
        }
        else g_choice.store(int(g_menu.selected));
        break;
    case kRoster:
        if (RegisterRoster(ctx, base, s0, s1, GRead32(base, c + 76))) SetPhase(kStage);
        break;
    case kStage:
    {
        const uint32_t phase = GRead32(base, c + kStagePhase);
        const int arena = TekkenForceArena();
        // sub_8227B2F0 commits the arena to the battle settings and plays
        // cue 8256. Commit the same result without a menu sound or pad event.
        if (phase != 1 || GRead32(base, s0 + kState) != kStagePicking) break;
        const int cell = GridCell(base, kStageGrid, 4, arena);
        if (cell < 0) break;
        PPCContext settings = ctx;
        sub_825B7370(settings, base);
        if (!settings.r3.u32) break;
        GWrite32(base, c + kStageCursor, cell);
        GWrite32(base, settings.r3.u32 + kBattleArena, arena);
        GWrite32(base, c + kStagePhase, 2);
        GWrite32(base, s0 + kNextState, kStageReady);
        if (Diag()) std::fprintf(stderr, "[tf-select] arena=%d cell=%d\n", arena, cell);
        SetPhase(kDone);
        break;
    }
    default:
        break;
    }
}

void TekkenForceSelectFrame(PPCContext& ctx, uint8_t* base)
{
    if (!TfOn()) return;
    UpdateSelection(ctx, base);
    // Include the confirmation frame in the loading screen.
    TekkenForcePublishOverlay(base);
}

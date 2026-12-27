#include "kernel_shared.h"
#include "gpu_render.h"
#include "tekken_force_settings.h"
#include "tekken_force_controls.h"
#include "tekken_force_focus.h"
#include "tekken_force_overlap.h"
#include "tekken_force_camera_diagnostics.h"
#include "tekken_force_camera_follow.h"
#include "tekken_force_arena.h"
#include "tekken_force_stage.h"
#include "classic_sound.h"
#include "classic_ai.h"
#include "classic_boss.h"
#include "classic_soldier.h"
#include "classic_gait.h"
#include "classic_armor.h"
#include "classic_pressure.h"
#include "classic_stride.h"
#include "classic_reaction.h"
#include "classic_damage.h"
#include "tekken_force_stage_hud.h"
#include <algorithm>
#include <vector>
#include <unordered_map>
#include <atomic>
#include <array>
#include <bit>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <numbers>
#include <chrono>

extern "C" PPC_FUNC(__imp__sub_823A70F0);
extern "C" PPC_FUNC(__imp__sub_823A9700);
extern "C" PPC_FUNC(__imp__sub_823A9778);
extern "C" PPC_FUNC(__imp__sub_823A9D88);
extern "C" PPC_FUNC(__imp__sub_823AC118);
extern "C" PPC_FUNC(__imp__sub_824D0D58);
extern "C" PPC_FUNC(__imp__sub_824D0D78);
extern "C" PPC_FUNC(__imp__sub_82545EE0);
extern "C" PPC_FUNC(__imp__sub_82541C90);
extern "C" PPC_FUNC(__imp__sub_82542D18);
extern "C" PPC_FUNC(__imp__sub_822CB9F0);
extern "C" PPC_FUNC(__imp__sub_82294410);
extern "C" PPC_FUNC(__imp__sub_82446C38);
extern "C" PPC_FUNC(__imp__sub_822F5E50);
extern "C" PPC_FUNC(__imp__sub_822CC7C8);
extern "C" PPC_FUNC(__imp__sub_822CBD80);
extern "C" PPC_FUNC(__imp__sub_822CD798);
extern "C" PPC_FUNC(__imp__sub_822CDA88);
extern "C" PPC_FUNC(__imp__sub_822D4B68);
extern "C" PPC_FUNC(__imp__sub_822D4E10);
extern "C" PPC_FUNC(__imp__sub_822D3580);
extern "C" PPC_FUNC(__imp__sub_822E1ED0);
extern "C" PPC_FUNC(__imp__sub_822E2060);
extern "C" PPC_FUNC(__imp__sub_822E2590);
extern "C" PPC_FUNC(__imp__sub_822E2B40);
extern "C" PPC_FUNC(__imp__sub_822E31C8);
extern "C" PPC_FUNC(__imp__sub_822E36C0);
extern "C" PPC_FUNC(__imp__sub_822E3E18);
extern "C" PPC_FUNC(__imp__sub_822E4350);
extern "C" PPC_FUNC(__imp__sub_822E4650);
extern "C" PPC_FUNC(__imp__sub_822E75F0);
extern "C" PPC_FUNC(__imp__sub_822E80D0);
extern "C" PPC_FUNC(__imp__sub_822F74C8);
extern "C" PPC_FUNC(__imp__sub_822F7F48);
extern "C" PPC_FUNC(__imp__sub_822F8C18);
extern "C" PPC_FUNC(__imp__sub_822FA6C8);
extern "C" PPC_FUNC(__imp__sub_822FA720);
extern "C" PPC_FUNC(__imp__sub_822FAF50);
extern "C" PPC_FUNC(__imp__sub_822FB4F8);
extern "C" PPC_FUNC(__imp__sub_822FB748);
extern "C" PPC_FUNC(__imp__sub_822FBF98);
extern "C" PPC_FUNC(__imp__sub_82303840);
extern "C" PPC_FUNC(__imp__sub_82303BB0);
extern "C" PPC_FUNC(__imp__sub_823165C8);
extern "C" PPC_FUNC(__imp__sub_82317BD0);
extern "C" PPC_FUNC(__imp__sub_82317EB0);
extern "C" PPC_FUNC(__imp__sub_82318FC0);
extern "C" PPC_FUNC(__imp__sub_8231DA80);
extern "C" PPC_FUNC(__imp__sub_82320AC8);
extern "C" PPC_FUNC(__imp__sub_82320C30);
extern "C" PPC_FUNC(__imp__sub_82320C88);
extern "C" PPC_FUNC(__imp__sub_82323CF8);
extern "C" PPC_FUNC(__imp__sub_82394F48);
extern "C" PPC_FUNC(__imp__sub_82396828);
extern "C" PPC_FUNC(__imp__sub_82396AE0);
extern "C" PPC_FUNC(__imp__sub_82397F60);
extern "C" PPC_FUNC(__imp__sub_82445A50);
extern "C" PPC_FUNC(__imp__sub_82446208);
extern "C" PPC_FUNC(__imp__sub_824D0970);
extern "C" PPC_FUNC(__imp__sub_825582D8);
extern "C" PPC_FUNC(__imp__sub_825B75B0);
void TekkenForceReadMoveAxes(int& horizontal, int& depth);
uint16_t TekkenForceReadButtons();
extern "C" PPC_FUNC(__imp__sub_82331B50);
extern "C" PPC_FUNC(__imp__sub_823D4690);
extern "C" PPC_FUNC(__imp__sub_824C75F8);
extern "C" PPC_FUNC(__imp__sub_82715898);
extern "C" PPC_FUNC(__imp__sub_827142C0);
extern "C" PPC_FUNC(__imp__sub_8249F158);
extern "C" PPC_FUNC(__imp__sub_823D4D38);
extern "C" PPC_FUNC(__imp__sub_823D53C0);
extern "C" PPC_FUNC(__imp__sub_823D11B8);
extern "C" PPC_FUNC(__imp__sub_822A8160);
extern "C" PPC_FUNC(__imp__sub_82314EA0);
void TekkenForceBlankScreen(bool on, bool loading = false);
void TekkenForcePublishOverlay(uint8_t* base);

unsigned TekkenForceBossCostume();
int TekkenForceDifficultyChoice();
int TekkenForcePauseChoice();
bool TekkenForceTransitioning();

namespace {
constexpr uint32_t kBattleState = 0x82EAC03Cu;
constexpr uint32_t kPracticeState = 21;
constexpr uint32_t kPracticeSettings = 0x82DD5F48u;
constexpr uint32_t kPracticeFlags = 0x82DD6034u;
constexpr uint32_t kFighterTable = 0x82E88878u;
constexpr uint32_t kPracticeExtra = 0x82EA71A0u;
constexpr uint32_t kFifthFighterSlot = kFighterTable + 4 * sizeof(uint32_t);
constexpr uint32_t kCombotFighter = 98, kCombotAlternate = 99, kPracticeDummyFighter = 118;
constexpr uint32_t kCombotIdle = 1438;     // Cb_sKAM00_
constexpr uint32_t kCombotApproach = 1439; // sWALK_00F
constexpr uint32_t kCombotWalkMove = 1444, kCombotWalkLoop = 1445;
constexpr uint32_t kCombotRun = 140, kCombotRunLast = 143; // sRUN__00F through sRUN__03F
constexpr uint32_t kCombotJab = 1503;      // Kz_lp00 from Combot's native move table
constexpr uint32_t kCombotFall = 41;       // Fall_sKAM
constexpr uint32_t kCombotFaceUp = 164, kCombotFaceDown = 176;
constexpr uint32_t kCombotRiseFaceUp = 188, kCombotRiseFaceDown = 235;
constexpr uint32_t kScene = 0x82E6B05Cu;
constexpr uint32_t kFighterModels = 0x82E6B540u;
constexpr uint32_t kCameraManagerOffset = 724;
constexpr uint32_t kRenderCameraOffset = 384;
constexpr uint32_t kProjectionOffset = 0xA0;
constexpr uint32_t kLife = 96; // Fighter's current life in 16.16 fixed point.
constexpr uint32_t kOpponent = 152;
constexpr uint32_t kContact = 156;
constexpr uint32_t kPartner = 172;
constexpr uint32_t kOnStage = 996;
constexpr uint32_t kSolo = 1012;
constexpr uint32_t kUsesCpuInput = 1032;
constexpr uint32_t kOnPoint = 7792;
constexpr uint32_t kTeam = 7936;
constexpr uint32_t kPosture = 875;
constexpr uint8_t kFirstDownedPosture = 12;
// Unlocked retreat and lateral movement use an even pace. Only a forward
// approach in a clear corridor uses the measured walking and sprint curves.
constexpr float kAdvanceWalk = 30.5f;
constexpr float kWalkStep = 24.0f;
constexpr float kEnemyStep = 14.0f;
// Start an attack while there is still room for native forward travel.
// This is a command radius, never a hitbox or contact override.
constexpr float kEnemyStrikeRange = 1160.0f;
constexpr float kEnemyApproachGap = 925.0f;
constexpr uint32_t kAttackButtons = 0xF000u;
constexpr uint32_t kDirectionButtons = 0x0Fu;
constexpr uint32_t kTagButton = 0x0200u;
constexpr uint32_t kWalkLeft = 0x04u, kWalkRight = 0x08u;

struct FixedCamera
{
    bool ready = false;
    std::array<float, 3> eye{}, target{}, up{};
    float centerX = 0.0f;
    float centerZ = 0.0f;
    float rightX = 1.0f;
    float rightZ = 0.0f;
    float pullback = 1.5f;
    float followX = 0.0f, followZ = 0.0f;
    std::array<uint32_t, 8> lens{};
    std::array<uint32_t, 16> projection{};
    std::array<uint32_t, 16> stationaryView{}, stationaryProjection{}, stationaryVp{};
    bool stationaryReady = false;
    tekken_force::HorizontalCameraFollow horizontal;
    tekken_force::classic::CameraTrack::Framing framing;
    tekken_force::FollowInput input{};
    float initialAlong = 0.0f;
    float floorY = 0.0f;
};

FixedCamera g_camera;
uint64_t g_cameraTick = 0;
unsigned g_cameraCombatFrames = 0;

enum class EnemyPhase { Approach, Windup, Recover };

struct EnemyController
{
    EnemyPhase phase = EnemyPhase::Recover;
    unsigned framesLeft = 0, entryAge = 0, approachAge = 0;
    unsigned chain = 0, attacks = 0;
    uint32_t playerLife = 0, command = 0;
    bool attackObserved = false, directStrike = false, guardedKick = false;
    bool againstIdle = false;
    int classicAttack = 0, previousAction = 0;
    bool riseProbe = false;
    uint64_t gaitTick = ~uint64_t(0);
    tekken_force::classic::SoldierSwing swing{};
    tekken_force::FloorPoint approachAxis{};
    float launchRange = 0;
    bool palmReset = false, palmBlocked = false, palmBearing = false;
    bool dashStart = false, pressureStart = false, longStart = false;
    unsigned consecutiveRun = 0;
    uint64_t downTick = 0;
    uint64_t recoverUntil = 0, previousUntil = 0;
    unsigned cpuRoll = 0;
    bool strikePending = false;
    uint64_t followupTick = 0;
    bool walking = false;
    unsigned defeatedFrames = 0;
    tekken_force::ExtraDefeat extraDefeat;
    bool entering = true;
    uint32_t entryLife = 0;
    uint32_t lastLife = 0;
    unsigned disengageFrames = 0;
    unsigned generation = 0, blocked = 0;
    tekken_force::SupportSpot support{};
    unsigned occupancy = 0;
    int lead = -1;
    tekken_force::FloorPoint path{};
    uint64_t strikeTick = 0, followupSent = 0, contactUntil = 0;
    tekken_force::ApproachContact contact{};
    tekken_force::StrikeBasis basis{};
    uint32_t committedMove = 0;
    bool committed = false;
};

constexpr unsigned kMaxEnemies = 4;
std::array<EnemyController, kMaxEnemies> g_enemies;
int g_attackOwner = -1;
unsigned g_nextAttacker = 0;
std::array<tekken_force::classic::CpuClock,2> g_cpu;
tekken_force::classic::CpuRandom g_cpuRandom;

unsigned CpuSlot(unsigned index) { return index == 3 ? 1u : 0u; }
tekken_force::WakeProtection g_wake;
unsigned g_turnFrames = 0;
struct PlayerCommit
{
    bool active = false;
    uint64_t tick = 0;
    tekken_force::FocusId target{};
    float angle = 0;
    uint32_t life = 0;
    bool singleButton = false;
};
PlayerCommit g_commit;
tekken_force::Focus g_focus;
unsigned g_generation = 0;
uint32_t g_target = 0;
tekken_force::SecondaryTarget g_secondary;
// The pose phase follows the gameplay decision. Keep its identity with
// the diagnostic sample so RB transitions can be compared on the same tick.
struct PoseSample
{
    uint64_t tick = 0;
    uint32_t animation = 0, pose = 0;
};
PoseSample g_poseSample;
tekken_force::LockMarker g_marker;
float g_markerX = 0, g_markerY = 0;
tekken_force::TargetAction g_rbEvent{};
tekken_force::FloorPoint g_requested{}, g_accepted{};
tekken_force::PlayerControls g_controls;
tekken_force::classic::AdvanceStride g_stride;
tekken_force::classic::LateralStride g_lateralStride;
tekken_force::classic::DepthTap g_depthTap;
tekken_force::TargetAction g_targetAction = tekken_force::TargetAction::None;
thread_local int g_drawingEnemyGauge = -1;
thread_local bool g_gaugeMirrored = false;
thread_local bool g_firstGaugeSprite = false;
thread_local float g_gaugeOriginX = 0.0f, g_gaugeOriginY = 0.0f, g_gaugeWidth = 0.0f;
bool g_spawnPartner = true;
bool g_fullRoster = false;
tekken_force::Stage g_stage;
tekken_force::Run g_run;
bool g_replayGate = false;
int g_replayPairCursor = -1;
// An isolated selection replay can exercise the rare soldier clips.
// Only replace choices at legal attack starts. Keep the normal movement,
// chain limits, active frames, contact tests and damage resolution.
int g_moveProbe = -1;
constexpr int kProbeActions[] = {305,376,3805,373,375,364};

const tekken_force::classic::CpuPace& EnemyPace()
{
    return tekken_force::classic::Pace(g_run.difficulty,g_stage.chapter);
}
bool g_continueArmed = false;
bool g_runningNativePairs = false;
uint32_t g_reassignedReserve = 0;
uint32_t g_reserveInput = 0;
uint32_t g_reserveTeam = 0;

struct FloorMotion
{
    uint32_t fighter = 0;
    float x = 0.0f, z = 0.0f;
    bool walking = false;
    uint32_t life = 0;
};

std::array<FloorMotion, kMaxEnemies + 1> g_motion;
std::array<FloorMotion, kMaxEnemies> g_entryMotion;
std::array<FloorMotion, kMaxEnemies + 1> g_walkMotion;
struct BodyMotion
{
    uint32_t fighter = 0;
    tekken_force::FloorPoint position{};
    bool lateral = false;
    tekken_force::BodyCore core{};
    uint64_t walkTick = ~uint64_t(0);
    tekken_force::FloorPoint walkOffset{};
    uint32_t walkMove = 0;
    uint32_t walkFrame = 0;
    bool walkStart = false;
    tekken_force::FloorPoint lastVisible{};
    // Native walk/idle carry uses the sweep before visual attack clearance.
    tekken_force::FloorPoint sweptPose{};
    uint64_t visibleTick = ~uint64_t(0);
    uint32_t visibleLife = 0;
    bool wasInMove = false;
    bool standingFinish = false;
    bool rising = false;
    bool walkRecovery = false;
    bool stoppedWalk = false;
    uint64_t riseTick = ~uint64_t(0);
    uint64_t displayedWalkTick = ~uint64_t(0);
    tekken_force::FloorPoint displayedWalk{};
    int walkIntent = 0, idleDirection = 0;
    uint64_t attackExitTick = ~uint64_t(0);
    uint64_t releaseTick = ~uint64_t(0);
    uint32_t releaseFrame = 0;
    tekken_force::FloorPoint releaseOrigin{};
    uint64_t launchTick = ~uint64_t(0);
    struct
    {
        uint64_t tick = ~uint64_t(0);
        tekken_force::FloorPoint at{};
        uint32_t life = 0;
        bool returning = false;
    } grip;
    struct
    {
        uint64_t tick = ~uint64_t(0);
        tekken_force::FloorPoint shift{};
        uint32_t life = 0;
    } yield;
};
std::array<BodyMotion, kMaxEnemies + 1> g_bodyMotion;
std::array<tekken_force::classic::Recoil, kMaxEnemies + 1> g_classicRecoil;
tekken_force::FloorPoint g_stepAxis{};
int g_stepDirection = 0;
float g_stepSide = 1.f;
bool g_arenaRun = false;

uint32_t g_walkEntryMoveset = 0, g_forwardWalkEntry = 0;

bool Enabled()
{
    static const bool enabled = [] {
        const char* value = std::getenv("TTT2_TEKKEN_FORCE");
        return value && std::strcmp(value, "1") == 0;
    }();
    return enabled;
}

bool InPractice(uint8_t* base)
{
    return Enabled() && GRead32(base, kBattleState) == kPracticeState;
}

uint32_t ActiveFighter(uint8_t* base, uint32_t side)
{
    if (side > 1) return 0;
    const uint32_t fighter = GRead32(base, kFighterTable + side * 4);
    if (fighter && GRead32(base, fighter + kOnPoint) == 0)
        return GRead32(base, fighter + kPartner);
    return fighter;
}

uint32_t PlayerFighter(uint8_t* base)
{
    const uint32_t side = GRead32(base, kPracticeSettings + 100);
    if (g_fullRoster && side < 2) return GRead32(base, kFighterTable + side * 4);
    return ActiveFighter(base, side);
}

uint32_t OpponentSide(uint8_t* base)
{
    return GRead32(base, kPracticeSettings + 100) ^ 1;
}

uint32_t EnemyFighter(uint8_t* base)
{
    return ActiveFighter(base, OpponentSide(base));
}

bool LoadedCombot(uint8_t* base, uint32_t fighter)
{
    if (!fighter || !GRead32(base, fighter + 136)) return false;
    const uint32_t id = GRead32(base, fighter + 88);
    return id == kCombotFighter || id == kCombotAlternate;
}

uint32_t EnemyPartner(uint8_t* base)
{
    const uint32_t side = OpponentSide(base);
    if (side > 1) return 0;
    const uint32_t lead = GRead32(base, kFighterTable + side * 4);
    const uint32_t reserve = lead ? GRead32(base, lead + kPartner) : 0;
    // The CPU reserve is the preloaded boss, with its own native moveset.
    return reserve && GRead32(base, reserve + 136) ? reserve : 0;
}

uint32_t PlayerLead(uint8_t* base)
{
    const uint32_t side = GRead32(base, kPracticeSettings + 100);
    return side < 2 ? GRead32(base, kFighterTable + side * 4) : 0;
}

bool FullRosterRequested(uint8_t* base)
{
    const uint32_t player = PlayerLead(base);
    const uint32_t reserve = player ? GRead32(base, player + kPartner) : 0;
    return LoadedCombot(base, reserve) && EnemyPartner(base) && LoadedCombot(base, kPracticeExtra) &&
           GRead32(base, kPracticeExtra + 3068);
}

std::array<uint32_t, kMaxEnemies> Enemies(uint8_t* base)
{
    const uint32_t second = EnemyPartner(base);
    if (!second) return {EnemyFighter(base)};
    const uint32_t first = GRead32(base, kFighterTable + OpponentSide(base) * 4);
    if (!g_fullRoster) return {first, second};
    return {first, second, GRead32(base, PlayerLead(base) + kPartner), kPracticeExtra};
}

bool IsEnemy(uint8_t* base, uint32_t actor)
{
    if (!actor) return false;
    const auto enemies = Enemies(base);
    return std::find(enemies.begin(), enemies.end(), actor) != enemies.end();
}

void ResetControllers(uint8_t* base)
{
    if (g_reassignedReserve)
    {
        GWrite32(base, g_reassignedReserve + kTeam, g_reserveTeam);
        GWrite32(base, g_reassignedReserve + kUsesCpuInput, g_reserveInput);
        g_reassignedReserve = 0;
    }
    g_enemies = {};
    g_wake = {};
    g_attackOwner = -1;
    g_nextAttacker = 0;
    g_cpu = {};
    g_turnFrames = 0;
    g_target = 0;
    g_secondary = {};
    g_focus = {};
    g_marker = {};
    g_markerX = g_markerY = 0;
    g_poseSample = {};
    g_commit = {};
    g_controls = {};
    g_targetAction = tekken_force::TargetAction::None;
    const float previousPullback = g_camera.pullback;
    g_camera.pullback = 1.0f + tekken_force::LoadCameraPullbackPercent() / 100.0f;
    if (g_camera.ready)
    {
        for (unsigned i = 0; i < 3; ++i)
            g_camera.eye[i] = g_camera.target[i] +
                (g_camera.eye[i] - g_camera.target[i]) * g_camera.pullback / previousPullback;
        const float aimY=g_camera.floorY+tekken_force::kCameraAimHeight*g_camera.pullback;
        g_camera.eye[1]+=aimY-g_camera.target[1];
        g_camera.target[1]=aimY;
        if (!TekkenForceLegacyCamera() && !TekkenForceStationaryCamera())
        {
            const float delta=g_camera.initialAlong-g_camera.horizontal.center;
            g_camera.eye[0]+=delta*g_camera.rightX;g_camera.eye[2]+=delta*g_camera.rightZ;
            g_camera.target[0]+=delta*g_camera.rightX;g_camera.target[2]+=delta*g_camera.rightZ;
            g_camera.horizontal.Reset(g_camera.initialAlong);
        }
    }
    g_spawnPartner = true;
    g_fullRoster = false;
    g_stage = {};
    tekken_force::classic::sound::Reset();
    g_continueArmed = false;
    g_motion = {};
    g_entryMotion = {};
    g_walkMotion = {};
    g_bodyMotion = {};
    g_walkEntryMoveset = 0;
    g_arenaRun = false;
    g_stepDirection = 0;
    g_cameraCombatFrames = 0;
    g_camera.framing = {};
}

bool Defeated(uint8_t* base, uint32_t fighter)
{
    return GRead32(base, fighter + kLife) == 0;
}

float ReadFloat(uint8_t* base, uint32_t address)
{
    return std::bit_cast<float>(GRead32(base, address));
}

void WriteFloat(uint8_t* base, uint32_t address, float value)
{
    GWrite32(base, address, std::bit_cast<uint32_t>(value));
}

uint32_t RenderCamera(uint8_t* base)
{
    const uint32_t scene = GRead32(base, kScene);
    const uint32_t manager = scene ? GRead32(base, scene + kCameraManagerOffset) : 0;
    return manager ? GRead32(base, manager + kRenderCameraOffset) : 0;
}

float FloorDepth(float x, float z)
{
    return -x * g_camera.rightZ + z * g_camera.rightX;
}

const char* MoveName(uint8_t* base, uint32_t move)
{
    const uint32_t name = move ? GRead32(base, move) : 0;
    return name ? reinterpret_cast<const char*>(base + name) : "";
}

bool LinearWalkName(const char* name)
{
    const char* walk = std::strstr(name, "sWALK");
    if (!walk) return false;
    // The common animations use sWALK_00F/B. Other characters have their
    // own sWALKF/B entries. Lateral sWALK_*L/R is a separate gesture.
    return walk[5] == 'F' || walk[5] == 'B' ||
           std::strncmp(walk, "sWALK_00F", 9) == 0 ||
           std::strncmp(walk, "sWALK_00B", 9) == 0;
}

bool NativeLinearWalk(uint8_t* base, uint32_t fighter)
{
    return LinearWalkName(MoveName(base, GRead32(base, fighter + 280)));
}

uint32_t ForwardWalkEntry(uint8_t* base, uint32_t moveset)
{
    if (g_walkEntryMoveset == moveset) return g_forwardWalkEntry;
    g_walkEntryMoveset = moveset;
    g_forwardWalkEntry = 0;
    const uint32_t table = GRead32(base, moveset + 416), count = GRead32(base, moveset + 420);
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t move = table + i * 112;
        const char* walk = std::strstr(MoveName(base, move), "sWALK");
        if (walk && (std::strcmp(walk, "sWALKF") == 0 || std::strcmp(walk, "sWALK_00F") == 0))
        {
            g_forwardWalkEntry = move;
            break;
        }
    }
    return g_forwardWalkEntry;
}

uint32_t ForwardRunEntry(uint8_t* base, uint32_t moveset)
{
    const auto table = GRead32(base,moveset+416);
    const auto count = GRead32(base,moveset+420);
    for (uint32_t i=0; i<count; ++i)
    {
        const auto entry = table + i*112;
        if (std::strcmp(MoveName(base,entry),"sRUN__00F")==0) return entry;
    }
    return 0;
}

bool CombotRetreatBank(uint8_t* base, uint32_t fighter)
{
    return tekken_force::classic::RetreatBank(fighter,
        [&](unsigned at) { return GRead32(base,at); },
        [&](unsigned at) { return GRead16(base,at); },
        [&](unsigned move) { return MoveName(base,move); });
}

bool CombotSideWalkBank(uint8_t* base, uint32_t fighter)
{
    return tekken_force::classic::SideWalkBank(fighter,
        [&](unsigned at) { return GRead32(base,at); },
        [&](unsigned at) { return GRead16(base,at); },
        [&](unsigned move) { return MoveName(base,move); });
}

bool NativeWalk(uint8_t* base, uint32_t fighter)
{
    const uint32_t moveset = GRead32(base, fighter + 136);
    if (!moveset) return false;
    constexpr uint32_t kMoveSize = 112;
    const uint32_t table = GRead32(base, moveset + 416);
    const uint32_t move = GRead32(base, fighter + 280);
    if (LoadedCombot(base, fighter) && move >= table + kCombotRun * kMoveSize &&
        move <= table + kCombotRunLast * kMoveSize) return true;
    if (tekken_force::classic::SideWalkClip(move,table) && g_fullRoster &&
        IsEnemy(base,fighter) && CombotSideWalkBank(base,fighter)) return true;
    if (fighter == kPracticeExtra)
    {
        return move == table + kCombotApproach * kMoveSize ||
               move == table + kCombotWalkMove * kMoveSize || move == table + kCombotWalkLoop * kMoveSize ||
               (tekken_force::classic::RetreatClip(move,table) && CombotRetreatBank(base,fighter));
    }
    const char* name = MoveName(base, move);
    if (fighter == PlayerFighter(base) && (g_stage.phase == tekken_force::Phase::Advance || g_arenaRun) &&
        (tekken_force::ForwardRun(name) || (g_controls.running && std::strcmp(name, "Co_fumuA00") == 0)))
        return true;
    // A roster boss can transition from a dash into its native run while
    // entering. Keep applying stage motion through the loop (e.g. Eddy).
    if (g_fullRoster && g_stage.Boss() && fighter == EnemyPartner(base) &&
        tekken_force::ForwardRun(name)) return true;
    return LinearWalkName(name) || std::strstr(name, "sDASH");
}

bool ExtraInMove(uint8_t* base, uint32_t moveId)
{
    constexpr uint32_t kMoveSize = 112;
    const uint32_t table = GRead32(base, GRead32(base, kPracticeExtra + 136) + 416);
    return GRead32(base, kPracticeExtra + 280) == table + moveId * kMoveSize;
}

bool NativeLateralName(const char* name)
{
    if (std::strncmp(name, "sYOKE", 5) == 0 || std::strncmp(name, "sSTEP_", 6) == 0) return true;
    return std::strncmp(name, "sWALK_", 6) == 0 && std::strlen(name) == 9 &&
           (name[8] == 'L' || name[8] == 'R');
}

bool NativeLateralMove(uint8_t* base, uint32_t fighter)
{
    return NativeLateralName(MoveName(base, GRead32(base, fighter + 280)));
}

bool CanWalk(uint8_t* base, uint32_t fighter)
{
    const uint8_t posture = GRead8(base, fighter + kPosture);
    const uint32_t moveset = GRead32(base, fighter + 136);
    if (!moveset || posture >= kFirstDownedPosture) return false;
    const uint32_t neutral = GRead32(base, moveset + 416) + 112 * GRead16(base, moveset + 138);
    // An attack can have standing posture too. Arena walking must not cancel it.
    return GRead32(base, fighter + 280) == neutral || NativeWalk(base, fighter) ||
           (fighter == PlayerFighter(base) && NativeLateralMove(base, fighter));
}

void FaceDirection(uint8_t* base, uint32_t fighter, float x, float z)
{
    if (std::abs(x) + std::abs(z) < 1.0f) return;
    const float radians = std::atan2(x, z);
    const auto angle = static_cast<uint16_t>(std::lround(radians * (32768.0f / std::numbers::pi_v<float>)));
    GWrite16(base, fighter + 14, angle);
    GWrite16(base, fighter + 190, angle);
    WriteFloat(base, fighter + 32, radians);
    WriteFloat(base, fighter + 184, radians);
}

void FaceForStrike(uint8_t* base, uint32_t fighter, uint32_t target)
{
    FaceDirection(base,fighter,ReadFloat(base,target)-ReadFloat(base,fighter),
        ReadFloat(base,target+8)-ReadFloat(base,fighter+8));
}

void SamplePlayerControls(uint8_t* base)
{
    int horizontal,depth;
    TekkenForceReadMoveAxes(horizontal,depth);
    const uint16_t buttons=TekkenForceReadButtons();
    const uint64_t now=uint64_t(std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count());
    // In GO, RB belongs to forward movement. Do not publish a
    // spurious Release or Nearest command while sprinting.
    if (g_stage.phase == tekken_force::Phase::Advance)
    {
        g_controls.freeMovement = true;
        g_controls.depthMotion = depth;
        g_controls.SampleAdvance(now,horizontal,(buttons & kAttackButtons) != 0,(buttons & 0x0200u) != 0);
        return;
    }
    const auto action=g_controls.Sample(now,(buttons&0x0200u)!=0,depth,(buttons&0xF000u)!=0);
    const bool locked = g_fullRoster && g_stage.phase == tekken_force::Phase::Fight &&
        !g_controls.freeMovement;
    const bool mobile = locked && CanWalk(base,PlayerFighter(base));
    if (locked && !mobile) g_controls.InterruptStep();
    const bool tap = mobile && g_target && !horizontal && !(buttons & (kAttackButtons | 0x0200u)) &&
        !g_controls.depthMotion && !g_commit.active && action == tekken_force::TargetAction::None;
    if (const int step = g_depthTap.Sample(g_cameraTick,depth,tap))
        g_controls.depthMotion = step;
    else if (g_depthTap.Crouch(g_cameraTick))
        g_controls.BeginCrouch();
    if (action!=tekken_force::TargetAction::None) g_targetAction=action;
}

void FaceFreeMovement(uint8_t* base,uint32_t fighter)
{
    if (!CanWalk(base,fighter) || (TekkenForceReadButtons()&0xF000u)) return;
    int horizontal,depth;
    TekkenForceReadMoveAxes(horizontal,depth);
    if (horizontal || depth)
        FaceDirection(base,fighter,horizontal*g_camera.rightX-depth*g_camera.rightZ,
            horizontal*g_camera.rightZ+depth*g_camera.rightX);
}

bool EncounterPair(uint8_t* base, uint32_t first, uint32_t second)
{
    if (!InPractice(base) || !g_camera.ready || !first || !second) return false;
    const uint32_t player = PlayerFighter(base);
    return (first == player && IsEnemy(base, second)) || (second == player && IsEnemy(base, first));
}

bool RejectHit(uint8_t* base, uint32_t attacker, uint32_t defender)
{
    if (InPractice(base) && g_camera.ready)
    {
        if (g_fullRoster && attacker == defender && attacker == PlayerFighter(base)) return true;
        if (IsEnemy(base, attacker) && IsEnemy(base, defender) && (attacker != defender || g_fullRoster)) return true;
    }
    if (!EncounterPair(base, attacker, defender)) return false;
    if (g_runningNativePairs) return true;
    return Defeated(base, attacker) || Defeated(base, defender) ||
           !GRead32(base, attacker + kOnStage) || !GRead32(base, defender + kOnStage);
}

void UpdateTarget(uint8_t* base, uint32_t player)
{
    SamplePlayerControls(base);
    const auto action = g_rbEvent = g_targetAction;
    // GO is always arena-controlled, even if RB was tapped with no actors.
    if (g_stage.phase == tekken_force::Phase::Advance) g_controls.freeMovement = true;
    g_targetAction = tekken_force::TargetAction::None;
    const auto enemies = Enemies(base);
    tekken_force::Candidates choices{};
    for (unsigned i=0; i<enemies.size(); ++i)
    {
        const auto e = enemies[i];
        if (!e || (g_fullRoster && !g_stage.Active(i)) ||
            !GRead32(base,e+kOnStage) || Defeated(base,e)) continue;
        const float x = ReadFloat(base,e)-ReadFloat(base,player);
        const float z = ReadFloat(base,e+8)-ReadFloat(base,player+8);
        const auto& ai = g_enemies[i];
        choices[i] = {g_fullRoster ? ai.generation : i+1, x*g_camera.rightX+z*g_camera.rightZ,
            FloorDepth(x,z),ai.entering,ai.contactUntil && ai.contactUntil >= g_cameraTick};
    }
    int x,z;
    TekkenForceReadMoveAxes(x,z);
    const bool safe = CanWalk(base,player) && !Defeated(base,player) && !g_stage.Finished();
    if ((safe && g_commit.tick != g_cameraTick) || (g_commit.active &&
        (GRead32(base,player+kLife) != g_commit.life || GRead8(base,player+kPosture) >= kFirstDownedPosture)))
        g_commit = {};
    const auto previous = g_focus.selected;
    g_focus.Decide(choices,action,g_controls.freeMovement,safe && !g_commit.active,
                   x,z,GRead32(base,player+1024) ? -1 : 1);
    if (action == tekken_force::TargetAction::None && !g_controls.freeMovement)
        g_focus.AutoTurn(choices,GRead32(base,player+1024) ? -1 : 1,
            safe && !g_commit.active && !g_controls.depthMotion &&
            !(TekkenForceReadButtons() & kAttackButtons),g_attackOwner);
    g_target = g_focus.selected.generation ? enemies[g_focus.selected.slot] : 0;
    if (g_stage.phase == tekken_force::Phase::Fight)
    {
        const bool interrupt = !safe || g_commit.active || g_controls.depthMotion ||
            (TekkenForceReadButtons() & kAttackButtons) || action != tekken_force::TargetAction::None;
        g_controls.EnterFight(x,z,interrupt,g_focus.OpenLane(choices),g_focus.selected.generation);
    }
    // Keep the extra Practice roster link intact. Only its temporary native
    // pose binding below sees the extra fighter as the opponent.
    if (safe && !g_commit.active)
    {
        if (g_target)
        {
            if (g_target != kPracticeExtra) GWrite32(base,player+kOpponent,g_target);
            FaceForStrike(base,player,g_target);
        }
        else if (g_controls.freeMovement) FaceFreeMovement(base,player);
    }
    if ((previous != g_focus.selected || action != tekken_force::TargetAction::None) &&
        std::getenv("TTT2_TF_DIAG"))
        std::fprintf(stderr,"[tf-target] actor=%08X free=%u pin=%u gen=%u tick=%llu\n",
            g_target,unsigned(g_controls.freeMovement),unsigned(g_focus.pinned),
            g_focus.selected.generation,(unsigned long long)g_cameraTick);
}

uint32_t FighterPose(const PPCContext& ctx, uint8_t* base, uint32_t fighter)
{
    PPCContext query = ctx;
    query.r3.u32 = fighter;
    __imp__sub_82396828(query, base);
    return query.r3.u32;
}

void SetPoseFloorPosition(uint8_t* base, uint32_t fighter, uint32_t pose, float x, float z)
{
    WriteFloat(base, fighter + 20, x);
    WriteFloat(base, fighter + 28, z);
    if (pose)
    {
        WriteFloat(base, pose + 48, x);
        WriteFloat(base, pose + 56, z);
    }
}

// Native dashes and walk loops may publish a fresh floor after the script
// step. Clip the movement, stored root and visible pose to one set of walls.
void ClassicWalls(float& x, float& z, bool enemy = false)
{
    if (!g_fullRoster || g_spawnPartner || !g_camera.ready) return;
    const float rx = g_camera.rightX, rz = g_camera.rightZ;
    const float dx = x-g_camera.centerX, dz = z-g_camera.centerZ;
    const float along = dx*rx+dz*rz-g_stage.origin;
    const float depth = dx*rz-dz*rx;
    float a = along, d = depth;
    g_stage.Constrain(a,d,enemy);
    x += (a-along)*rx+(d-depth)*rz;
    z += (a-along)*rz-(d-depth)*rx;
}

void BoundEnemyFloor(uint8_t* base, uint32_t fighter, float& x, float& z)
{
    if (!g_fullRoster || !fighter || !GRead32(base, fighter+kOnStage)) return;
    const auto enemies = Enemies(base);
    for (unsigned i = 0; i < enemies.size(); ++i)
        if (enemies[i] == fighter && g_stage.Active(i) && !g_enemies[i].entering)
            ClassicWalls(x,z,true);
}

void SetFloorPosition(PPCContext& ctx, uint8_t* base, uint32_t fighter, float x, float z)
{
    if (InPractice(base) && g_camera.ready && (fighter==PlayerFighter(base) || IsEnemy(base,fighter)))
        tekken_force::ClampArenaDepth(x,z,g_camera.centerX,g_camera.centerZ,g_camera.rightX,g_camera.rightZ);
    if (g_fullRoster && fighter == PlayerFighter(base)) ClassicWalls(x,z);
    else BoundEnemyFloor(base,fighter,x,z);
    // Keep the logical position and the pose origin used by the hit volumes in sync.
    const uint32_t pose = FighterPose(ctx, base, fighter);
    WriteFloat(base, fighter, x);
    WriteFloat(base, fighter + 8, z);
    SetPoseFloorPosition(base, fighter, pose, x, z);
}

void ConstrainArenaDepth(PPCContext& ctx,uint8_t* base,uint32_t fighter)
{
    const float x=ReadFloat(base,fighter),z=ReadFloat(base,fighter+8);
    float nextX=x,nextZ=z;
    tekken_force::ClampArenaDepth(nextX,nextZ,g_camera.centerX,g_camera.centerZ,g_camera.rightX,g_camera.rightZ);
    BoundEnemyFloor(base,fighter,nextX,nextZ);
    if (std::abs(nextX-x)>.001f || std::abs(nextZ-z)>.001f)
        SetFloorPosition(ctx,base,fighter,nextX,nextZ);
}

using tekken_force::FloorPoint;

FloorPoint FloorPosition(uint8_t* base, uint32_t fighter)
{
    return {ReadFloat(base, fighter), ReadFloat(base, fighter + 8)};
}

std::array<uint32_t, kMaxEnemies + 1> ArenaActors(uint8_t* base)
{
    const auto enemies = Enemies(base);
    return {PlayerFighter(base), enemies[0], enemies[1], enemies[2], enemies[3]};
}

bool SolidBody(uint8_t* base, uint32_t fighter)
{
    return fighter && GRead32(base, fighter + kOnStage) && !Defeated(base, fighter);
}

bool SolidBody(uint8_t* base, const BodyMotion& body)
{
    return SolidBody(base, body.fighter);
}

BodyMotion* FighterBody(uint32_t fighter)
{
    for (auto& body : g_bodyMotion)
        if (body.fighter == fighter) return &body;
    return nullptr;
}

void RefreshBodyCores(const PPCContext& ctx, uint8_t* base)
{
    constexpr unsigned kPushSpheres = 2512;
    constexpr unsigned kSphereSize = 16;
    constexpr unsigned kCoreIndices[] = {0, 3}; // Native upper body and pelvis.
    for (auto& body : g_bodyMotion)
    {
        body.core = {};
        if (!SolidBody(base, body)) continue;
        // The native push solver uses this pose origin. The gameplay root can
        // temporarily differ from it while a move changes stance or direction.
        const uint32_t pose = FighterPose(ctx, base, body.fighter);
        if (!pose) continue;
        const FloorPoint origin{ReadFloat(base, pose + 48), ReadFloat(base, pose + 56)};
        for (unsigned i = 0; i < body.core.size(); ++i)
        {
            const uint32_t sphere = body.fighter + kPushSpheres + kCoreIndices[i] * kSphereSize;
            const float x = ReadFloat(base, sphere) - origin.x;
            const float z = ReadFloat(base, sphere + 8) - origin.z;
            const float y = ReadFloat(base, sphere + 4);
            const float radius = ReadFloat(base, sphere + 12);
            // A freshly spawned/unbuilt skeleton may have no usable sphere.
            if (radius > 0.0f && radius < 900.0f && std::hypot(x, z) < 4000.f && std::isfinite(y))
                body.core[i] = {{x, z}, y, radius};
        }
        tekken_force::AnchorBodyCore(body.core);
    }
}

FloorPoint ClipBodyTravel(uint8_t* base, const BodyMotion& body, FloorPoint start,
                         FloorPoint end, uint32_t separateFrom = 0)
{
    tekken_force::ClampArenaDepth(end.x, end.z, g_camera.centerX, g_camera.centerZ,
        g_camera.rightX, g_camera.rightZ);
    if (&body == &g_bodyMotion[0]) ClassicWalls(end.x,end.z);
    float travel = 1.0f;
    for (const auto& other : g_bodyMotion)
        if (other.fighter != body.fighter && other.fighter != separateFrom && SolidBody(base, other))
            travel = std::min(travel,
                tekken_force::BodyTravelFraction(start, end, body.core, other.position, other.core));
    return {std::lerp(start.x, end.x, travel), std::lerp(start.z, end.z, travel)};
}

void MoveWithBodyContact(PPCContext& ctx, uint8_t* base, uint32_t fighter, FloorPoint end)
{
    const FloorPoint start = FloorPosition(base, fighter);
    auto* body = FighterBody(fighter);
    const FloorPoint accepted = body && SolidBody(base, *body) ? ClipBodyTravel(base, *body, start, end) : end;
    if (accepted.x != start.x || accepted.z != start.z)
        SetFloorPosition(ctx, base, fighter, accepted.x, accepted.z);
    if (body) body->position = FloorPosition(base, fighter);
    if (body == &g_bodyMotion[0])
    {
        g_requested = {end.x-start.x, end.z-start.z};
        g_accepted = {body->position.x-start.x, body->position.z-start.z};
    }
}

void SaveBodyPositions(uint8_t* base)
{
    const auto actors = ArenaActors(base);
    for (unsigned i = 0; i < actors.size(); ++i)
    {
        // A reinforcement resets its own slot in UpdateStage. Preserve the
        // other fighters' visible anchors and consumed animation offsets.
        if (actors[i] && g_bodyMotion[i].fighter == actors[i]) continue;
        g_bodyMotion[i] = {};
        if (!SolidBody(base, actors[i])) continue;
        g_bodyMotion[i] = {actors[i], FloorPosition(base, actors[i]),
            i == 0 && NativeLateralMove(base, actors[i])};
    }
}

bool LockedLinearWalk(uint8_t* base, uint32_t fighter)
{
    return fighter == PlayerFighter(base) && g_target && !g_controls.freeMovement &&
           !g_controls.depthMotion && !g_controls.Steering() && NativeLinearWalk(base, fighter);
}

float MoveApart(PPCContext& ctx, uint8_t* base, unsigned index,
                uint32_t separateFrom, FloorPoint direction, float distance);

// Diagnostic only. Use a separate, new file for the collision and model passes.
static FILE* ReachTrace()
{
    static FILE* out = [] {
        const char* path = std::getenv("TTT2_TF_REACH_TRACE");
        return path && *path ? std::fopen(path,"wx") : nullptr;
    }();
    return out;
}

static int LookTraceLevel()
{
    static const int level = [] {
        const char* value = std::getenv("TTT2_TF_LOOK_TRACE");
        return value && *value == '2' ? 2 : value && *value == '1' ? 1 : 0;
    }();
    return level;
}

// Allow a walking guard to yield to the occupied get-up pose just as
// it would to the standing player. Keep the same per-actor push limit,
// depth clamp, third-body sweep and pending walk restoration.
static void ReserveRise(PPCContext& ctx, uint8_t* base, const BodyMotion& player)
{
    const auto at = player.sweptPose;
    for (unsigned i = 1; i < g_bodyMotion.size(); ++i)
    {
        const auto& other = g_bodyMotion[i];
        if (!SolidBody(base,other) || !CanWalk(base,other.fighter) ||
            g_enemies[i-1].entering || g_enemies[i-1].committed ||
            other.visibleTick + 1 != g_cameraTick ||
            other.visibleLife != GRead32(base,other.fighter+kLife)) continue;
        const float x = other.position.x-at.x, z = other.position.z-at.z;
        const float length = std::hypot(x,z);
        if (length < 1.f) continue;
        const FloorPoint away{x/length,z/length};
        const float needed = tekken_force::BodySeparation(at,player.core,other.position,other.core,away);
        if (needed < 1.f) continue;
        MoveApart(ctx,base,i,0,away,std::min(needed+1.f,tekken_force::kPoseLimit));
    }
}

void ResolveNativeBodyMotion(PPCContext& ctx, uint8_t* base)
{
    // Resolve each native displacement against positions already accepted in
    // this pass, or the previous positions of fighters still to be processed.
    for (auto& motion : g_bodyMotion)
    {
        const uint32_t fighter = motion.fighter;
        if (!SolidBody(base, fighter)) continue;
        const auto proposed = FloorPosition(base, fighter);
        auto end = proposed;
        FloorPoint start = motion.position;
        const bool player = fighter == PlayerFighter(base);
        if (player)
        {
            ClassicWalls(start.x,start.z);
            motion.position = start;
        }
        if (player && g_cameraTick - motion.visibleTick <= 1)
        {
            // The duel can recenter both roots after a distant relock, even
            // mid-dash. Allow a large native commit if it lands on the visible
            // movement, but not a teleport far from both the pose and root.
            const bool idleOrDash = motion.visibleLife == GRead32(base, fighter + kLife) &&
                CanWalk(base, fighter) &&
                ((!motion.wasInMove && !NativeWalk(base, fighter) && !NativeLateralMove(base, fighter)) ||
                 std::strstr(MoveName(base, GRead32(base, fighter + 280)), "sDASH"));
            if (tekken_force::RecenteredRoot(start, motion.sweptPose, end, idleOrDash))
            {
                // The duel also overwrites the model transform. Keep the
                // per-frame animation origin (including a dash's offset)
                // when it is continuous with the last accepted pose.
                const FloorPoint animated{ReadFloat(base, fighter + 20), ReadFloat(base, fighter + 28)};
                const auto pose = std::hypot(animated.x - motion.sweptPose.x,
                                             animated.z - motion.sweptPose.z) <= 300.f
                    ? animated : motion.sweptPose;
                WriteFloat(base, fighter, start.x);
                WriteFloat(base, fighter + 8, start.z);
                SetPoseFloorPosition(base, fighter, FighterPose(ctx, base, fighter), pose.x, pose.z);
                continue;
            }
            // Walk and idle replace the native pose origin. Carry the swept
            // endpoint into the new stance and any pending walk restoration.
            // One pass may exhaust the guard's push budget. While the
            // same lead is still displayed, retry once on the next tick.
            const bool rise = motion.rising && motion.riseTick != g_cameraTick &&
                motion.visibleTick + 1 == g_cameraTick && motion.visibleLife == GRead32(base,fighter+kLife) &&
                g_stage.phase == tekken_force::Phase::Fight && !g_controls.freeMovement &&
                !g_controls.depthMotion && !g_commit.active;
            const bool carry = rise && motion.walkRecovery && LockedLinearWalk(base,fighter) &&
                g_rbEvent == tekken_force::TargetAction::None &&
                tekken_force::HoldRiseLead(motion.sweptPose,start,{g_camera.rightX,g_camera.rightZ},motion.walkIntent);
            if ((motion.wasInMove || carry) && CanWalk(base, fighter) &&
                (NativeLinearWalk(base, fighter) || !NativeWalk(base, fighter)) &&
                !NativeLateralMove(base, fighter))
            {
                if (motion.standingFinish && motion.visibleTick + 1 == g_cameraTick &&
                    motion.visibleLife == GRead32(base,fighter+kLife))
                    motion.attackExitTick = g_cameraTick;
                auto accepted = ClipBodyTravel(base, motion, start, motion.sweptPose);
                if (rise) motion.riseTick = g_cameraTick;
                if (rise && tekken_force::BlockedRise(start,motion.sweptPose,accepted))
                {
                    ReserveRise(ctx,base,motion);
                    accepted = ClipBodyTravel(base,motion,start,motion.sweptPose);
                    if (LookTraceLevel() == 2)
                        std::fprintf(stderr,"[tf-rise-root] %llu %.2f %.2f %.2f %.2f %.2f %.2f\n",
                            (unsigned long long)g_cameraTick,start.x,start.z,motion.sweptPose.x,
                            motion.sweptPose.z,accepted.x,accepted.z);
                }
                motion.position = end = start = accepted;
                motion.wasInMove = false;
                g_motion[0] = {};
                g_walkMotion[0] = {};
                SetFloorPosition(ctx, base, fighter, start.x, start.z);
            }
        }
        // On release the native loop may commit the whole unused tail
        // as it switches to idle. Its individual strides have already
        // been consumed. Preserve knockback, attacks and actual turns.
        if (player && !motion.walkIntent && (motion.stoppedWalk || motion.walkMove) &&
            g_stage.phase == tekken_force::Phase::Fight && g_target &&
            !g_controls.freeMovement && !g_controls.depthMotion && !g_commit.active &&
            g_rbEvent == tekken_force::TargetAction::None && CanWalk(base,fighter) &&
            !NativeLateralMove(base,fighter) && motion.visibleLife == GRead32(base,fighter+kLife) &&
            g_cameraTick - motion.visibleTick <= 1)
        {
            if (motion.displayedWalkTick + 1 == g_cameraTick && !motion.walkRecovery &&
                std::hypot(start.x-motion.displayedWalk.x,start.z-motion.displayedWalk.z) <= 48.f)
            {
                motion.position = start = ClipBodyTravel(base,motion,start,motion.displayedWalk);
                motion.displayedWalkTick = ~uint64_t(0);
            }
            if (!NativeWalk(base,fighter)) end = start;
        }
        const bool lateral = player && NativeLateralMove(base, fighter);
        const bool steeredWalk = CanWalk(base, fighter) && (player ?
            (g_controls.depthMotion || g_controls.freeMovement || g_controls.Steering() || !g_target)
            : NativeWalk(base,fighter));
        if (LockedLinearWalk(base, fighter))
        {
            // Miguel can lean 85 mm ahead of his idle root. At walk entry
            // keep the displayed origin, then consume the native stride once.
            // Never carry an old lean through a loop, hit, retreat or RB tap.
            if (!motion.walkMove && !motion.wasInMove && !motion.lateral &&
                motion.visibleTick + 1 == g_cameraTick &&
                motion.visibleLife == GRead32(base, fighter + kLife) &&
                g_rbEvent == tekken_force::TargetAction::None && SolidBody(base, g_target))
            {
                int x, z;
                TekkenForceReadMoveAxes(x,z);
                const float along = (ReadFloat(base,g_target)-start.x)*g_camera.rightX +
                                    (ReadFloat(base,g_target+8)-start.z)*g_camera.rightZ;
                if (!z)
                {
                    const auto entry = tekken_force::WalkEntryPoint(start, motion.sweptPose,
                        {g_camera.rightX,g_camera.rightZ}, x, along);
                    if (entry.x != start.x || entry.z != start.z)
                        motion.position = start = ClipBodyTravel(base, motion, start, entry);
                }
            }
            // The native root gets the accumulated walk cycle again when the
            // loop restarts. The animation phase consumes the per-frame motion.
            SetFloorPosition(ctx, base, fighter, start.x, start.z);
            motion.lateral = false;
            continue;
        }
        if (lateral || steeredWalk || (motion.lateral && CanWalk(base, fighter)))
            end = start;
        motion.lateral = lateral;
        const FloorPoint accepted = ClipBodyTravel(base, motion, start, end);
        if (accepted.x != proposed.x || accepted.z != proposed.z)
            SetFloorPosition(ctx, base, fighter, accepted.x, accepted.z);
        motion.position = accepted;
    }
}

// A standing non-walk can also be guard, hit stun or a paired move. Only
// extend an unchanged, single-button attack commitment into the pose pass.
// Chords (including throw inputs) retain native positioning and look control.
bool CommittedStrike(uint8_t* base, uint32_t player)
{
    // The native sweep supplies up to four attack shapes. A button
    // sampled just before a transition is insufficient on its own.
    const auto shapes = GRead8(base,player+890);
    return shapes > 0 && shapes <= 4 && g_commit.active && g_commit.singleButton && !g_stage.Finished() &&
        g_commit.life == GRead32(base,player+kLife) &&
        GRead8(base,player+kPosture) < kFirstDownedPosture;
}

constexpr uint32_t kMiguel = 36;

bool MiguelRecovering(uint8_t* base, uint32_t fighter)
{
    return g_stage.phase == tekken_force::Phase::Fight && GRead32(base,fighter+84) == kMiguel &&
        tekken_force::MiguelReleaseFloor(GRead8(base,fighter+kPosture),
            MoveName(base,GRead32(base,fighter+280)),GRead32(base,fighter+212));
}

void ResolveModelBodyMotion(PPCContext& ctx, uint8_t* base)
{
    // Native attacks and stance changes can move a model's origin while
    // leaving its gameplay root in place. Sweep that separate displacement
    // before publishing the model, using the same cores as floor movement.
    std::array<FloorPoint, kMaxEnemies + 1> visible{};
    std::array<FloorPoint, kMaxEnemies + 1> requested{}, starts{};
    std::array<uint32_t, kMaxEnemies + 1> poses{};
    std::array<bool, kMaxEnemies + 1> active{};
    // Resolve from the positions seen together on the previous tick. Mixing
    // a lunging player's pose with an enemy's uncorrected root can yank both
    // fighters backwards as the native motion commits.
    for (unsigned i = 0; i < visible.size(); ++i)
    {
        const auto& body = g_bodyMotion[i];
        visible[i] = g_cameraTick - body.visibleTick <= 1 ? body.lastVisible : body.position;
    }
    const FloorPoint priorPlayer = visible[0];
    for (unsigned i = 0; i < visible.size(); ++i)
    {
        auto& body = g_bodyMotion[i];
        if (!SolidBody(base, body)) continue;
        const uint32_t pose = FighterPose(ctx, base, body.fighter);
        if (!pose) continue;
        FloorPoint proposed{ReadFloat(base, pose + 48), ReadFloat(base, pose + 56)};
        active[i] = true;
        poses[i] = pose;
        requested[i] = proposed;
        // The guest constructs another walk origin between steering and
        // publication. Keep the model, sweeps and corrected floor together.
        if (NativeWalk(base,body.fighter) && CanWalk(base,body.fighter) &&
            (i || g_controls.freeMovement || g_controls.depthMotion || !g_target))
            proposed = body.position;
        // The late walk can advance farther than the early sweep.
        // Start the next contact sweep at that displayed position so
        // the guard sees the occupied space before it leans in.
        const FloorPoint right{g_camera.rightX,g_camera.rightZ};
        const bool held = !i && body.idleDirection && body.visibleTick + 1 == g_cameraTick &&
            body.visibleLife == GRead32(base,body.fighter+kLife) && !g_commit.active &&
            g_stage.phase == tekken_force::Phase::Fight && g_target && !g_controls.freeMovement &&
            !g_controls.depthMotion && g_rbEvent == tekken_force::TargetAction::None &&
            CanWalk(base,body.fighter) && !NativeLateralMove(base,body.fighter);
        if (held && body.displayedWalkTick + 1 == g_cameraTick && LockedLinearWalk(base,body.fighter) &&
            tekken_force::AgainstWalk(body.displayedWalk,visible[i],right,body.walkIntent))
            visible[i] = body.displayedWalk;
        const FloorPoint start = visible[i];
        // The gameplay root may stop against a crowd or at the depth
        // limit while the last attack pose is still far ahead. Keep the
        // model on its own swept path through the late walk publication.
        if (!i)
        {
            const bool fresh = g_cameraTick - body.visibleTick <= 1 &&
                body.visibleLife == GRead32(base,body.fighter+kLife);
            const bool mobile = CanWalk(base,body.fighter);
            // The last stride can feed a fresh origin into the idle
            // animation. Keep X/Z on the accepted floor until movement,
            // damage, a new move or a target change takes over.
            body.stoppedWalk = fresh && mobile && !body.walkIntent &&
                (body.stoppedWalk || body.walkMove) && !g_commit.active &&
                g_stage.phase == tekken_force::Phase::Fight && g_target &&
                g_rbEvent == tekken_force::TargetAction::None && !g_controls.freeMovement &&
                !g_controls.depthMotion && !NativeLateralMove(base,body.fighter) &&
                (!NativeWalk(base,body.fighter) || NativeLinearWalk(base,body.fighter));
            if (body.stoppedWalk) proposed = body.position;
            else if (held && !NativeWalk(base,body.fighter) && !body.rising && !body.standingFinish &&
                     !body.walkRecovery && tekken_force::AgainstWalk(start,proposed,right,body.idleDirection))
                proposed = start;
            if (MiguelRecovering(base,body.fighter))
            {
                // The hit has its own native timing. Sweep only Miguel's
                // remaining animation motion against the surrounding crowd.
                const auto frame = GRead32(base,body.fighter+212);
                if (body.releaseTick == g_cameraTick) proposed = start;
                else
                {
                    const auto origin = proposed;
                    if (fresh && body.releaseTick+1 == g_cameraTick && body.releaseFrame &&
                        (frame == body.releaseFrame || frame == body.releaseFrame+1))
                        proposed = tekken_force::MiguelReleaseStep(start,body.releaseOrigin,origin);
                    body.releaseOrigin = origin;
                    body.releaseTick = g_cameraTick;
                    body.releaseFrame = frame;
                }
            }
            else body.releaseFrame = 0;
            const auto state = GRead8(base,body.fighter+kPosture);
            const bool finishing = fresh && (body.standingFinish || body.walkRecovery || body.rising) &&
                g_stage.phase == tekken_force::Phase::Fight && !g_controls.freeMovement &&
                !g_controls.depthMotion && mobile && !NativeLateralMove(base,body.fighter);
            const bool keepPose = tekken_force::HoldStoppedPose(body.stoppedWalk,body.walkRecovery,
                                                               start,body.position);
            body.walkRecovery = false;
            if (finishing && NativeWalk(base,body.fighter) && !NativeLinearWalk(base,body.fighter))
            {
                // The last target may be gone. Do not wait for selection
                // to stop a dash resetting to the pre-attack root.
                if (g_rbEvent == tekken_force::TargetAction::None &&
                    tekken_force::HoldDashLead(start,proposed,{g_camera.rightX,g_camera.rightZ},body.walkIntent))
                {
                    proposed = start;
                    body.walkRecovery = true;
                }
            }
            else if (finishing)
            {
                auto goal = body.position;
                if (keepPose)
                    goal = start;
                else if (body.rising && LockedLinearWalk(base,body.fighter) &&
                    g_rbEvent == tekken_force::TargetAction::None &&
                    tekken_force::HoldRiseLead(start,goal,{g_camera.rightX,g_camera.rightZ},body.walkIntent))
                    goal = start;
                else if (LockedLinearWalk(base,body.fighter) && SolidBody(base,g_target) &&
                         g_rbEvent == tekken_force::TargetAction::None)
                {
                    const float along = (ReadFloat(base,g_target)-goal.x)*g_camera.rightX +
                                        (ReadFloat(base,g_target+8)-goal.z)*g_camera.rightZ;
                    goal = tekken_force::PursuitGoal(goal,start,{g_camera.rightX,g_camera.rightZ},
                                                     body.walkIntent,along);
                }
                body.walkRecovery = goal.x != body.position.x || goal.z != body.position.z ||
                    std::hypot(start.x-body.position.x,start.z-body.position.z) > 48.f;
                if (body.walkRecovery) proposed = goal;
            }
            // Follow a knockdown into its get-up frames only. Postures
            // 2 and 3 also occur during ordinary movement and guarding.
            if (mobile)
                body.rising = body.rising && body.walkRecovery;
            else
                body.rising = !g_commit.active && g_stage.phase == tekken_force::Phase::Fight &&
                    !g_controls.freeMovement && (state == tekken_force::kLaunchPosture || state == 20 ||
                    (fresh && body.rising && (state == 2 || state == 3)));
            body.standingFinish = !mobile && state == 1 &&
                (!g_commit.active || g_commit.singleButton);
            if (body.standingFinish && g_fullRoster && !g_stage.Boss() &&
                g_stage.phase == tekken_force::Phase::Fight && !g_controls.freeMovement &&
                g_classicRecoil[0].Settled(g_cameraTick,GRead32(base,body.fighter+kLife),
                    GRead32(base,body.fighter+280),GRead32(base,body.fighter+212)))
                proposed = body.position;
            // A recoiling opponent can be well ahead of its gameplay root.
            // Sweep the lunge against the same blockers and depth band as
            // the eventual walk commit, then check visible bodies as usual.
            // The last KO can start GO before the finisher ends. Keep
            // its depth clipped until native walking actually resumes.
            if (body.standingFinish && (g_stage.phase == tekken_force::Phase::Advance ||
                (g_stage.phase == tekken_force::Phase::Fight && !g_controls.freeMovement)))
                proposed = ClipBodyTravel(base,body,body.position,proposed);
            else if (GRead8(base,body.fighter+kPosture) == 5 && !mobile &&
                     (!g_commit.active || g_commit.singleButton) &&
                     g_stage.phase == tekken_force::Phase::Fight && !g_controls.freeMovement)
                tekken_force::ClampArenaDepth(proposed.x,proposed.z,g_camera.centerX,g_camera.centerZ,
                                              g_camera.rightX,g_camera.rightZ);
        }
        // A turn or the next attack in a combo can change the pose origin
        // on frame one. Preserve damage impulses and grounded reactions.
        if (!body.walkRecovery && g_cameraTick - body.visibleTick <= 1 &&
            GRead8(base, body.fighter + kPosture) < kFirstDownedPosture &&
            body.visibleLife == GRead32(base, body.fighter + kLife))
            proposed = tekken_force::PoseStep(start, proposed);
        const auto sweep = [&](FloorPoint to) {
            float travel = 1.0f;
            for (unsigned j = 0; j < visible.size(); ++j)
                if (i != j && SolidBody(base, g_bodyMotion[j]))
                    travel = std::min(travel,
                        tekken_force::BodyTravelFraction(start, to, body.core, visible[j], g_bodyMotion[j].core));
            return FloorPoint{std::lerp(start.x,to.x,travel),std::lerp(start.z,to.z,travel)};
        };
        const auto posture = GRead8(base,body.fighter+kPosture);
        if (!i && (posture == tekken_force::kLaunchPosture || posture == 20) &&
            g_stage.phase == tekken_force::Phase::Fight && !g_controls.freeMovement &&
            g_cameraTick - body.visibleTick <= 1 && body.visibleLife == GRead32(base,body.fighter+kLife) &&
            tekken_force::RecoveryFloor(posture,CanWalk(base,body.fighter),g_commit.active && !g_commit.singleButton))
        {
            // A direct sweep can pin the falling player against a leaning
            // attacker. Try a short oblique slide from the same start.
            visible[i] = body.visibleTick == g_cameraTick ? start :
                tekken_force::RecoverFall(start,proposed,GRead32(base,body.fighter+212),[&](FloorPoint to) {
                    tekken_force::ClampArenaDepth(to.x,to.z,g_camera.centerX,g_camera.centerZ,
                                                  g_camera.rightX,g_camera.rightZ);
                    return sweep(to);
                });
        }
        else if (body.walkRecovery)
        {
            // With a retained lead the goal is purely a depth adjustment.
            // An oblique retry could undo that lead against a blocker.
            const bool retained = proposed.x != body.position.x || proposed.z != body.position.z;
            visible[i] = body.visibleTick == g_cameraTick ? start :
                retained ? sweep(proposed) :
                tekken_force::RecoverPose(start,proposed,sweep,body.rising ? 32.f : 120.f);
        }
        else if (i && !g_stage.Boss() && g_stage.phase == tekken_force::Phase::Fight &&
                 posture < kFirstDownedPosture && body.visibleTick+1 == g_cameraTick &&
                 body.visibleLife == GRead32(base,body.fighter+kLife) &&
                 (CanWalk(base,body.fighter) || g_enemies[i-1].directStrike))
        {
            // When a second guard blocks the direct sweep, the native
            // attack pose can stay pinned behind it while the physical
            // root has already advanced. Try the same short, oblique
            // sweeps as a recovering walk, using every occupied core.
            visible[i] = tekken_force::RecoverPose(start,proposed,[&](FloorPoint to) {
                tekken_force::ClampArenaDepth(to.x,to.z,g_camera.centerX,g_camera.centerZ,
                                              g_camera.rightX,g_camera.rightZ);
                return sweep(to);
            },180.f);
        }
        else
            visible[i] = sweep(proposed);
        starts[i] = visible[i];
        // The sweep blocks new penetration, but a guard or strike can already
        // have leaned into the player at the start of the model update.
        // Correct only the enemy pose, keeping the accepted walk roots intact.
        if (i && SolidBody(base, g_bodyMotion[0]))
        {
            const auto from = visible[i];
            const auto clip = [&](FloorPoint to) {
                tekken_force::ClampArenaDepth(to.x, to.z, g_camera.centerX, g_camera.centerZ,
                                              g_camera.rightX, g_camera.rightZ);
                float fraction = 1.0f;
                for (unsigned j = 1; j < visible.size(); ++j)
                    if (i != j && SolidBody(base, g_bodyMotion[j]))
                        fraction = std::min(fraction, tekken_force::BodyTravelFraction(
                            from, to, body.core, visible[j], g_bodyMotion[j].core));
                return FloorPoint{std::lerp(from.x, to.x, fraction), std::lerp(from.z, to.z, fraction)};
            };
            visible[i] = tekken_force::ClearEnemyPose(visible[0], g_bodyMotion[0].core, from, body.core, clip);
        }
    }
    // Wait for all model sweeps before trying to move a blocked group.
    if (active[0])
    {
        const auto clamp = [](FloorPoint point) {
            tekken_force::ClampArenaDepth(point.x, point.z, g_camera.centerX, g_camera.centerZ,
                                          g_camera.rightX, g_camera.rightZ);
            return point;
        };
        for (unsigned i = 1; i < visible.size(); ++i)
        {
            if (!active[i]) continue;
            const auto from = visible[i];
            const auto trySlide = [&](FloorPoint to) {
                auto trial = visible;
                return tekken_force::SlideCrowd(trial, starts, g_bodyMotion, active, i, clamp(to), clamp)
                    ? trial[i] : from;
            };
            const auto best = tekken_force::ClearEnemyPose(visible[0], g_bodyMotion[0].core, from,
                                                           g_bodyMotion[i].core, trySlide);
            if (best.x != from.x || best.z != from.z)
                tekken_force::SlideCrowd(visible, starts, g_bodyMotion, active, i, best, clamp);
        }
        auto& player = g_bodyMotion[0];
        player.wasInMove = !CanWalk(base,player.fighter);
        const bool strike = player.wasInMove && CommittedStrike(base,player.fighter) &&
            player.visibleLife == g_commit.life;
        // An attack shape can end before the final turning pose clears
        // the defender. Let only the player yield in this gap. Do not
        // prolong the hit, push the crowd again or move the walk origin.
        const bool gap = player.wasInMove && g_commit.active && g_commit.singleButton &&
            player.visibleLife == g_commit.life && player.visibleLife == GRead32(base,player.fighter+kLife) &&
            g_stage.phase == tekken_force::Phase::Fight && !g_controls.freeMovement &&
            GRead8(base,player.fighter+kPosture) < kFirstDownedPosture &&
            !GRead8(base,player.fighter+890);
        // A counterhit can drop the commitment a tick before the
        // attacker's torso clears. The player's standing reaction may
        // still be pinned between the attacker and a launched opponent.
        const bool reaction = player.standingFinish && !g_commit.active &&
            g_stage.phase == tekken_force::Phase::Fight && !g_controls.freeMovement &&
            g_attackOwner >= 0 && active[g_attackOwner+1] &&
            player.visibleLife == GRead32(base,player.fighter+kLife);
        // A buffered standing move can outlive both the attack button
        // and the enemy's turn. Retain player-only clearance until it ends.
        const bool followThrough = player.standingFinish && !g_commit.active && !reaction &&
            g_stage.phase == tekken_force::Phase::Fight && !g_controls.freeMovement &&
            player.visibleLife == GRead32(base,player.fighter+kLife);
        if ((strike || reaction || gap || followThrough) && player.visibleTick == g_cameraTick &&
            (player.lastVisible.x != player.sweptPose.x || player.lastVisible.z != player.sweptPose.z))
        {
            // Republishing the same attack cannot grant a second push.
            visible[0] = player.lastVisible;
        }
        else
        {
            player.sweptPose = visible[0];
            if ((strike || reaction) && player.visibleTick + 1 == g_cameraTick)
                tekken_force::ResolveAttackPose(visible,starts,priorPlayer,g_bodyMotion,active,clamp);
            else if ((gap || followThrough) && player.visibleTick + 1 == g_cameraTick)
                visible[0] = tekken_force::LimitAttackPose(visible,priorPlayer,g_bodyMotion,active,clamp);
        }
        ClassicWalls(visible[0].x,visible[0].z);
        g_camera.horizontal.ObservePose(visible[0].x * g_camera.rightX + visible[0].z * g_camera.rightZ, g_cameraTick);
    }
    for (unsigned i = 0; i < visible.size(); ++i)
    {
        if (!active[i]) continue;
        g_bodyMotion[i].lastVisible = visible[i];
        g_bodyMotion[i].visibleTick = g_cameraTick;
        g_bodyMotion[i].visibleLife = GRead32(base, g_bodyMotion[i].fighter + kLife);
        if (visible[i].x != requested[i].x || visible[i].z != requested[i].z)
            SetPoseFloorPosition(base, g_bodyMotion[i].fighter, poses[i], visible[i].x, visible[i].z);
    }
}

float MoveApart(PPCContext& ctx, uint8_t* base, unsigned index,
                uint32_t separateFrom, FloorPoint direction, float distance)
{
    auto& body = g_bodyMotion[index];
    const FloorPoint start = body.position;
    const FloorPoint end{start.x + direction.x * distance, start.z + direction.z * distance};
    const auto accepted = ClipBodyTravel(base, body, start, end, separateFrom);
    const float dx = accepted.x - start.x, dz = accepted.z - start.z;
    if (dx == 0.0f && dz == 0.0f) return 0.0f;
    SetFloorPosition(ctx, base, body.fighter, accepted.x, accepted.z);
    body.position = accepted;
    // Keep the arena's pending walk/entrance restoration at the corrected point.
    auto& walk = g_walkMotion[index];
    if (walk.fighter == body.fighter) { walk.x += dx; walk.z += dz; }
    if (index)
    {
        auto& entry = g_entryMotion[index - 1];
        if (entry.fighter == body.fighter) { entry.x += dx; entry.z += dz; }
    }
    return std::max(0.0f, dx * direction.x + dz * direction.z);
}

void SeparateBodyCores(PPCContext& ctx, uint8_t* base)
{
    constexpr float kMaxCorrection = 120.0f;
    std::array<float, kMaxEnemies + 1> remaining{};
    remaining.fill(kMaxCorrection);
    // A pose can lean into contact even when the root is stationary. Push the
    // enemy first in a player pair, sharing the correction if it is boxed in.
    for (unsigned i = 0; i < g_bodyMotion.size(); ++i)
        for (unsigned j = i + 1; j < g_bodyMotion.size(); ++j)
        {
            auto& a = g_bodyMotion[i];
            auto& b = g_bodyMotion[j];
            if (!SolidBody(base, a) || !SolidBody(base, b)) continue;
            const float dx = b.position.x - a.position.x, dz = b.position.z - a.position.z;
            const float length = std::hypot(dx, dz);
            const FloorPoint away = length > 1.0f ? FloorPoint{dx / length, dz / length}
                                                 : FloorPoint{g_camera.rightX, g_camera.rightZ};
            const float overlap = tekken_force::BodySeparation(a.position, a.core, b.position, b.core, away);
            if (overlap < 1.0f) continue;
            const float moved = MoveApart(ctx, base, j, a.fighter, away, std::min(overlap, remaining[j]));
            remaining[j] = std::max(0.0f, remaining[j] - moved);
            float needed = std::min(overlap - moved, remaining[i]);
            // A breathing guard backed against another guard can
            // otherwise nudge a held walk backwards a mm each tick.
            // Try one short tangent first. Preserve actual hits, crowd
            // pressure and the original per-body push budget.
            if (!i && needed > 1.f && needed <= 8.f && remaining[j] > 0.f &&
                a.walkIntent && LockedLinearWalk(base,a.fighter) && !g_commit.active &&
                g_stage.phase == tekken_force::Phase::Fight && CanWalk(base,a.fighter) &&
                CanWalk(base,b.fighter) && !g_enemies[j-1].committed && !g_enemies[j-1].entering)
            {
                for (const auto& blocker : g_bodyMotion)
                {
                    if (&blocker==&a || &blocker==&b || !SolidBody(base,blocker)) continue;
                    const FloorPoint probe{b.position.x+away.x*needed,b.position.z+away.z*needed};
                    if (tekken_force::BodyTravelFraction(b.position,probe,b.core,
                                                         blocker.position,blocker.core)>=1.f) continue;
                    const auto tangent = tekken_force::GuardTangent(b.position,blocker.position,away);
                    if (tangent.x*away.x+tangent.z*away.z < .2f) continue;
                    const float slide = tekken_force::BodySeparation(a.position,a.core,b.position,b.core,tangent);
                    if (slide <= 0.f || slide > std::min(16.f,remaining[j])) continue;
                    const float movedSide = MoveApart(ctx,base,j,a.fighter,tangent,slide);
                    remaining[j] = std::max(0.f,remaining[j]-movedSide);
                    needed = std::min(needed,tekken_force::BodySeparation(a.position,a.core,b.position,b.core,away));
                    break;
                }
            }
            if (needed > 1.0f)
                remaining[i] = std::max(0.0f, remaining[i] -
                    MoveApart(ctx, base, i, b.fighter, {-away.x, -away.z}, needed));
        }
}

bool PlayerBlocksApproach(uint32_t enemy, uint32_t player, float dx, float dz, float range)
{
    // Opponents still attack when the player core stops them just outside
    // the default strike trigger. Contact with another enemy does not count.
    // A leaning torso can stop the approach beyond 950 mm. Still require
    // a blocked sweep against the player before allowing a contact strike.
    if (range >= 1400.0f) return false;
    const auto* actor = FighterBody(enemy);
    const auto* target = FighterBody(player);
    if (!actor || !target) return false;
    const float probe = 32.0f / std::max(1.0f, range);
    const FloorPoint end{actor->position.x + dx * probe, actor->position.z + dz * probe};
    return tekken_force::BodyTravelFraction(actor->position, end, actor->core,
                                             target->position, target->core) < 1.0f;
}

void ActivateEnemy(PPCContext& ctx, uint8_t* base, uint32_t enemy, uint32_t player, float along, float depth)
{
    const uint32_t contact = GRead32(base, player + kContact);
    GWrite32(base, enemy + kOnPoint, 1);
    GWrite32(base, enemy + kTeam, OpponentSide(base));
    GWrite32(base, enemy + kUsesCpuInput, 1);
    PPCContext spawn = ctx;
    spawn.r3.u32 = enemy;
    spawn.r4.u32 = player;
    spawn.r5.u32 = 7; // Practice position reset.
    spawn.r6.u32 = 0; // Use the standing move.
    __imp__sub_8231DA80(spawn, base);
    GWrite32(base, player + kContact, contact);
    GWrite32(base, enemy + kOnStage, 1);
    if (enemy == kPracticeExtra)
    {
        GWrite32(base, enemy + 92, 4); // Health record resolves its owner through slot 4.
        GWrite32(base, enemy + 108, GRead32(base, EnemyFighter(base) + 108));
        spawn.r3.u32 = enemy + kLife - 4;
        __imp__sub_824D0D58(spawn, base);
    }
    SetFloorPosition(ctx, base, enemy,
        g_camera.centerX + along * g_camera.rightX - depth * g_camera.rightZ,
        g_camera.centerZ + along * g_camera.rightZ + depth * g_camera.rightX);
    FaceForStrike(base, enemy, player);
}

void MoveOnFloor(PPCContext& ctx, uint8_t* base, uint32_t fighter, float alongStep, float depthStep)
{
    const float x = ReadFloat(base, fighter);
    const float z = ReadFloat(base, fighter + 8);
    const float offsetX = x - g_camera.centerX, offsetZ = z - g_camera.centerZ;
    const float rightX = g_camera.rightX, rightZ = g_camera.rightZ;
    // Use the stage floor rather than the prototype's 3.2 m by 1.6 m rectangle.
    // The native stage update remains responsible for its geometry and boundaries.
    const float along = offsetX * rightX + offsetZ * rightZ + alongStep;
    const float across = FloorDepth(offsetX, offsetZ) + depthStep;
    const float nextX = g_camera.centerX + along * rightX - across * rightZ;
    const float nextZ = g_camera.centerZ + along * rightZ + across * rightX;
    MoveWithBodyContact(ctx, base, fighter, {nextX, nextZ});
}

void ReconcileWalk(PPCContext& ctx, uint8_t* base, uint32_t fighter, FloorMotion& motion)
{
    const bool walking = NativeWalk(base, fighter) ||
        (fighter == PlayerFighter(base) && NativeLateralMove(base, fighter));
    const bool walkEnded = motion.walking && CanWalk(base, fighter);
    if (motion.fighter == fighter && motion.life == GRead32(base,fighter+kLife) && (walking || walkEnded))
        SetFloorPosition(ctx, base, fighter, motion.x, motion.z);
    motion.walking = walking;
}

bool NativeDuelLocomotion()
{
    return g_target && !g_controls.freeMovement && !g_controls.depthMotion && !g_controls.Steering();
}

void MovePlayer(PPCContext& ctx, uint8_t* base, uint32_t fighter)
{
    if (NativeDuelLocomotion())
    {
        g_stepDirection = 0;
        return;
    }
    const float before=ReadFloat(base,fighter)*g_camera.rightX+ReadFloat(base,fighter+8)*g_camera.rightZ;
    int horizontal, depth;
    TekkenForceReadMoveAxes(horizontal, depth);
    if (!g_controls.freeMovement) depth=g_controls.depthMotion;
    if (g_controls.freeMovement || !g_target || g_controls.Steering())
    {
        g_stepDirection = 0;
        const bool advance = g_stage.phase == tekken_force::Phase::Advance || g_controls.Steering();
        const bool sprint = advance && g_controls.running && horizontal > 0;
        const float speed = advance && horizontal > 0 ? g_stride.Step(g_cameraTick, sprint)
            : advance ? kAdvanceWalk : kWalkStep;
        const float step = horizontal && depth ? speed * 0.70710678f : speed;
        MoveOnFloor(ctx,base,fighter,horizontal*step,depth*step);
        const float after = ReadFloat(base,fighter)*g_camera.rightX+ReadFloat(base,fighter+8)*g_camera.rightZ;
        g_camera.input.sprint = sprint;
        g_camera.input.accepted = after - before;
        g_camera.horizontal.ObserveWalk(before, after);
        return;
    }
    const auto start = FloorPosition(base, fighter);
    const auto target = FloorPosition(base, g_target);
    const float dx = target.x - start.x, dz = target.z - start.z;
    const float distance = std::hypot(dx, dz);
    if (distance < 1.0f) return;
    const float side = GRead32(base, fighter + 1024) ? -1.0f : 1.0f;
    // Keep the launch side even if the selected opponent crosses.
    const float along = dx*g_camera.rightX + dz*g_camera.rightZ;
    if (g_stepDirection != depth)
    {
        g_stepAxis = tekken_force::StepAxis(dx,dz,g_camera.rightX,g_camera.rightZ);
        g_stepDirection = depth;
        g_stepSide = std::copysign(1.f,along);
    }
    float speed = kWalkStep;
    if (depth && !horizontal)
    {
        const unsigned generation = g_fullRoster && g_stage.phase == tekken_force::Phase::Fight ?
            g_focus.selected.generation : 0;
        speed = g_lateralStride.Step(g_cameraTick,depth,generation);
        if (g_lateralStride.Track(generation,along*g_stepSide,distance))
            g_stepAxis = tekken_force::StepAxis(dx,dz,g_camera.rightX,g_camera.rightZ);
        else if (generation && g_lateralStride.frame == 1)
            g_stepAxis = {-g_camera.rightZ,g_camera.rightX};
    }
    float vx = horizontal * side * dx / distance + depth * g_stepAxis.x;
    float vz = horizontal * side * dz / distance + depth * g_stepAxis.z;
    if (depth && !horizontal)
    {
        g_lateralStride.Turn(vx,vz,g_stepSide);
        g_lateralStride.Straighten(vx,vz,g_camera.rightX,g_camera.rightZ);
    }
    const float step = speed / std::max(1.0f, std::hypot(vx, vz));
    MoveWithBodyContact(ctx, base, fighter, {start.x + step * vx, start.z + step * vz});
    g_camera.horizontal.ObserveWalk(before,
        ReadFloat(base,fighter)*g_camera.rightX+ReadFloat(base,fighter+8)*g_camera.rightZ);
}

void SeparateEnemies(PPCContext& ctx, uint8_t* base, const std::array<uint32_t, kMaxEnemies>& enemies)
{
    constexpr float spacing = 1100.0f;
    for (unsigned i = 0; i < enemies.size(); ++i)
        for (unsigned j = i + 1; j < enemies.size(); ++j)
        {
            const uint32_t a = enemies[i], b = enemies[j];
            if (!a || !b || Defeated(base,a) || Defeated(base,b) ||
                !GRead32(base,a+kOnStage) || !GRead32(base,b+kOnStage) ||
                g_enemies[i].entering || g_enemies[j].entering) continue;
            float dx = ReadFloat(base,b)-ReadFloat(base,a), dz = ReadFloat(base,b+8)-ReadFloat(base,a+8);
            float distance = std::hypot(dx,dz);
            if (distance >= spacing) continue;
            if (distance < 1.0f) { dx = g_camera.rightX; dz = g_camera.rightZ; distance = 1.0f; }
            const bool moveA = int(i) != g_attackOwner && CanWalk(base,a);
            const bool moveB = int(j) != g_attackOwner && CanWalk(base,b);
            const unsigned movable = unsigned(moveA) + unsigned(moveB);
            if (!movable) continue;
            const float step = std::min(24.0f,(spacing-distance)/float(movable));
            dx *= step/distance; dz *= step/distance;
            if (moveA) MoveWithBodyContact(ctx,base,a,{ReadFloat(base,a)-dx,ReadFloat(base,a+8)-dz});
            if (moveB) MoveWithBodyContact(ctx,base,b,{ReadFloat(base,b)+dx,ReadFloat(base,b+8)+dz});
        }
}

bool ReleasedSoldier(uint8_t* base, uint32_t fighter, const EnemyController& ai)
{
    return ai.swing.Matches(GRead32(base,fighter+280),ai.generation,GRead32(base,fighter+kLife),
                            GRead8(base,fighter+kPosture)) &&
           ai.swing.Released(g_cameraTick-ai.strikeTick,GRead32(base,fighter+212),GRead8(base,fighter+890));
}

bool CanPressure(uint8_t* base, uint32_t enemy, uint32_t player, const EnemyController& ai)
{
    const float dx = ReadFloat(base,player)-ReadFloat(base,enemy);
    const float dz = ReadFloat(base,player+8)-ReadFloat(base,enemy+8);
    const float along = dx*g_camera.rightX+dz*g_camera.rightZ;
    const float depth = FloorDepth(dx,dz);
    const float range = std::hypot(dx,dz);
    if (ai.committed && !tekken_force::classic::CanLinkLow(ai.swing.action,range)) return false;
    if (ai.committed && tekken_force::classic::RetreatAcross(g_stage.chapter,g_stage.actors[3].rank,
            enemy == kPracticeExtra,ai.swing.followThrough && !ai.againstIdle,ai.swing.action,
            ai.chain,ai.basis.along*along,depth,range)) return true;
    if (ai.longStart && !ai.committed)
        return tekken_force::classic::LongLine(along,depth,range,ai.basis.along);
    if (tekken_force::classic::PressureLine(along,depth,range,ai.basis.along)) return true;
    if (!ai.committed && ai.basis.along*along > 0 &&
        (tekken_force::classic::CloseFlank(along,depth,range) ||
         (g_stage.chapter == 3 && tekken_force::classic::CrossingTurn(enemy == kPracticeExtra,
             g_stage.actors[3].rank,ai.attacks,along,depth,range)))) return true;
    if (!ai.committed || !ai.swing.move) return false;
    float projection = dx*ai.approachAxis.x+dz*ai.approachAxis.z;
    if (GRead32(base,player+kLife) >= ai.playerLife)
        return ai.againstIdle && tekken_force::classic::GuardedKickLine(
            ai.swing,along*ai.basis.along,range,projection);
    // A sidestep during startup can change the line of an actual hit.
    // Use the confirmed recoil direction for the next decision only.
    const auto& recoil = g_classicRecoil[0];
    if (ai.swing.action == 301 && recoil.soldierAction == 301 && recoil.tick > ai.strikeTick &&
        recoil.applied == recoil.Duration() && recoil.life == GRead32(base,player+kLife))
        projection = -(dx*recoil.axisX+dz*recoil.axisZ);
    // Right kick strings can travel diagonally. Keep the original
    // attack line when the preceding strike pushed the victim straight back.
    if ((ai.swing.action == 296 || ai.swing.action == 301) && along*ai.basis.along > 0 &&
        range <= (ai.swing.action == 301 ? 1980.f : 1900.f) && projection > .95f*range) return true;
    return tekken_force::classic::RecoilLine(along*ai.basis.along,depth,range,projection);
}

void ScheduleAttack(uint8_t* base, uint32_t player, const std::array<uint32_t, kMaxEnemies>& enemies)
{
    unsigned incomingRunner = kMaxEnemies;
    const auto knockedDown = [&](uint32_t actor, const EnemyController& turn) {
        const auto posture = GRead8(base,actor+kPosture);
        return posture >= kFirstDownedPosture &&
            !(turn.committed && turn.swing.Matches(GRead32(base,actor+280),turn.generation,
                                                   GRead32(base,actor+kLife),posture));
    };
    // Force uses two CPU records. Slot 3 is the extra mob, while the
    // native boss replaces the first mob after the preceding clear.
    for (unsigned i=0; i<enemies.size(); ++i)
    {
        const auto actor = enemies[i];
        if (!actor || !SolidBody(base,actor) || !g_stage.Active(i)) continue;
        auto& turn = g_enemies[i];
        const float dx = ReadFloat(base,player)-ReadFloat(base,actor);
        const float dz = ReadFloat(base,player+8)-ReadFloat(base,actor+8);
        const float range = std::hypot(dx,dz);
        const bool contact = tekken_force::classic::Pressing(range) ||
            (!g_stage.Boss() && actor == g_target && CanWalk(base,actor) && CanWalk(base,player) &&
             !g_controls.freeMovement && (g_bodyMotion[0].walkFrame & 1) &&
             range <= tekken_force::classic::standingGap + .5f &&
             (dx*g_camera.rightX+dz*g_camera.rightZ)*g_bodyMotion[0].walkIntent < 0.f);
        const bool hit = turn.lastLife && GRead32(base,actor+kLife) < turn.lastLife;
        const bool down = knockedDown(actor,turn);
        if (down) turn.downTick = g_cameraTick;
        if (hit || down)
        {
            turn.swing = {};
            turn.recoverUntil = turn.previousUntil = 0;
        }
        const bool occupied = !CanWalk(base,actor);
        if (turn.swing.move && occupied && g_cameraTick > turn.strikeTick + 1 &&
            !turn.swing.Matches(GRead32(base,actor+280),turn.generation,GRead32(base,actor+kLife),
                                GRead8(base,actor+kPosture)))
        {
            turn.swing = {};
            turn.recoverUntil = 0;
        }
        const bool locked = turn.swing.move ?
            (occupied || g_cameraTick < turn.recoverUntil) &&
                turn.swing.HoldsClock(g_cameraTick-turn.strikeTick,g_wake.waiting) &&
                !tekken_force::classic::ProbeRecovery(g_stage.chapter,g_stage.actors[i].rank,i==3,
                    turn.attacks,turn.swing,g_cameraTick-turn.strikeTick,turn.againstIdle) :
            turn.committed && occupied;
        auto& clock = g_cpu[CpuSlot(i)];
        clock.Tick(i==3,g_cameraTick,range,contact,locked,hit,turn.entering && !turn.entryAge);
        // Only the Doctor can skip the opening wait. Allow the Fortress
        // palm to commit from the approach after the normal clock expires.
        if (g_attackOwner < 0 && g_stage.Boss() && i == tekken_force::Stage::bossSlot &&
            turn.entering && !hit && !down && !occupied && !g_wake.waiting &&
            clock.decision && clock.partnerDelay < 0 && SolidBody(base,player) &&
            GRead8(base,player+kPosture) < kFirstDownedPosture &&
            (tekken_force::classic::DoctorProbe(g_stage.chapter,turn.attacks,turn.entryAge,range) ||
             (!clock.delay && clock.closing > 0 && range <= 1880.f &&
              tekken_force::classic::OpeningPalm(g_stage.chapter,GRead32(base,actor+84),
                  turn.attacks,FloorDepth(dx,dz),range))))
        {
            g_attackOwner = int(i);
            g_turnFrames = 0;
            turn.entering = false;
            turn.phase = EnemyPhase::Recover;
            turn.strikePending = true;
            turn.basis = {turn.generation,dx*g_camera.rightX+dz*g_camera.rightZ,GRead32(base,actor+kLife)};
            turn.approachAxis = {dx/range,dz/range};
            clock.delay = 0;
        }
    }
    if (g_attackOwner >= 0)
    {
        const uint32_t owner = enemies[g_attackOwner];
        auto& turn = g_enemies[g_attackOwner];
        const bool interrupted = !owner || !SolidBody(base,owner) ||
            knockedDown(owner,turn) ||
            (turn.lastLife && GRead32(base,owner+kLife) < turn.lastLife);
        const bool finished = !interrupted && turn.phase == EnemyPhase::Recover && !turn.framesLeft &&
            !turn.strikePending && CanWalk(base, owner);
        const bool stalled = !interrupted && (++g_turnFrames > 300 || turn.blocked >= 30) && CanWalk(base, owner);
        const bool lostFocus = !turn.committed && g_target && g_target != owner &&
            EnemyPace().offTarget == 4096;
        auto& cpu = g_cpu[CpuSlot(g_attackOwner)];
        bool handoff = false;
        if (!interrupted && !turn.committed && turn.phase == EnemyPhase::Approach && !g_stage.Boss())
        {
            const unsigned other = g_attackOwner == 3 ? 0u : 3u;
            const auto candidate = enemies[other];
            const auto& supporting = g_enemies[other];
            const bool closing = supporting.entering && tekken_force::classic::ClosingPartner(
                turn.previousAction,turn.guardedKick && g_cameraTick <= turn.previousUntil,
                cpu.delay,supporting.walking,std::hypot(supporting.path.x,supporting.path.z));
            if (g_stage.Active(other) && SolidBody(base,candidate) && (!supporting.entering || closing) &&
                CanWalk(base,candidate))
            {
                const float x = ReadFloat(base,player)-ReadFloat(base,candidate);
                const float z = ReadFloat(base,player+8)-ReadFloat(base,candidate+8);
                const float dx = ReadFloat(base,player)-ReadFloat(base,owner);
                const float dz = ReadFloat(base,player+8)-ReadFloat(base,owner+8);
                const float distance = std::hypot(x,z);
                const bool ready = (distance <= kEnemyStrikeRange && tekken_force::StrikeAligned(FloorDepth(x,z))) ||
                    tekken_force::classic::FlankHandoff(g_turnFrames,g_target == candidate,
                        x*g_camera.rightX+z*g_camera.rightZ,FloorDepth(x,z),distance);
                const auto ownerRange = std::hypot(dx,dz);
                const auto ownerDepth = FloorDepth(dx,dz);
                // The support can complete a close turn on the next
                // decision. Don't yield a ready flank as a stalled walk.
                const bool turning = g_attackOwner == 3 && turn.attacks && g_stage.chapter >= 2 &&
                    g_stage.actors[3].rank >= 2 && !turn.blocked &&
                    tekken_force::classic::CloseFlank(dx*g_camera.rightX+dz*g_camera.rightZ,ownerDepth,ownerRange);
                handoff = tekken_force::classic::YieldApproach(g_turnFrames,cpu.delay,ownerRange,
                              turning || tekken_force::StrikeAligned(ownerDepth),ready) &&
                          tekken_force::classic::CanTakeLead(g_cpu[CpuSlot(other)],EnemyPace(),
                              !g_target || g_target == candidate,distance,closing);
                if (handoff && closing) incomingRunner = other;
            }
        }
        // A soldier can release the attacking turn after its last hit
        // frame even though its own body has not returned to neutral yet.
        // Do not interrupt the outgoing animation or its recovery clock.
        const auto age = g_cameraTick-turn.strikeTick;
        const bool direct = !interrupted && !g_stage.Boss() && turn.swing.move &&
            turn.phase == EnemyPhase::Recover && turn.committed && !turn.strikePending;
        const bool playerDown = g_wake.waiting || GRead8(base,player+kPosture) >= kFirstDownedPosture;
        const int miss = direct && playerDown ? tekken_force::classic::FallingLink(turn.swing,
            g_attackOwner == 3,turn.chain,GRead32(base,player+kLife) < turn.playerLife) : 0;
        const bool readyToLink = direct && turn.attackObserved && turn.chain < EnemyPace().chainLimit &&
            (!playerDown || miss) && SolidBody(base,player) &&
            g_stage.phase == tekken_force::Phase::Fight && cpu.partnerDelay < 0 &&
            turn.swing.window.link && age >= turn.swing.window.link && age <= turn.swing.window.neutral;
        const bool inactive = direct && (CanWalk(base,owner) || ReleasedSoldier(base,owner,turn));
        if (inactive && readyToLink && !turn.swing.evaluated && !stalled && !lostFocus)
        {
            if (!cpu.decision) return;
            turn.swing.evaluated = true;
            const bool hit = GRead32(base,player+kLife) < turn.playerLife;
            // A jab that missed the whole defender has no lock to
            // sustain. A guarded strike can still take a defended link.
            const bool missedJab = turn.swing.action == 295 && !hit && !turn.swing.contact;
            const bool lowFinish = g_attackOwner == 3 && turn.swing.action == 355 && hit;
            const bool redirect = tekken_force::classic::PairedMid(g_stage.chapter,
                g_stage.actors[g_attackOwner].rank,g_attackOwner == 3,turn.swing.action,
                turn.chain,hit,!hit && turn.swing.contact && !turn.againstIdle) ||
                tekken_force::classic::PartnerMid(g_attackOwner == 3,
                g_stage.actors[g_attackOwner].rank,turn.swing.action,turn.chain,hit,g_cpuRandom.NextMove()) ||
                tekken_force::classic::LowRedirect(g_attackOwner == 3,
                g_stage.actors[g_attackOwner].rank,turn.swing.action,turn.chain,hit,g_cpuRandom.NextMove());
            if (miss || (!lowFinish && !missedJab && CanPressure(base,owner,player,turn) &&
                (redirect || tekken_force::classic::ContinueAttack(EnemyPace(),turn.chain,hit,
                    g_moveProbe == 2 && turn.swing.action == 376 ? 0u : g_cpuRandom.LinkRoll(g_attackOwner == 3)))))
            {
                turn.swing.pendingMiss = miss;
                turn.swing.link = true;
                turn.strikePending = true;
                turn.pressureStart = true;
                turn.dashStart = false;
                turn.recoverUntil = 0;
                return;
            }
        }
        if (inactive && !turn.swing.link && g_cameraTick < turn.recoverUntil)
        {
            const unsigned other = g_attackOwner == 3 ? 0u : 3u;
            const auto partner = enemies[other];
            if (g_stage.Active(other) && SolidBody(base,partner) && !g_enemies[other].entering &&
                g_cameraTick >= g_enemies[other].recoverUntil && CanWalk(base,partner))
            {
                const float dx = ReadFloat(base,player)-ReadFloat(base,partner);
                const float dz = ReadFloat(base,player+8)-ReadFloat(base,partner+8);
                const float range = std::hypot(dx,dz);
                const float along = dx*g_camera.rightX+dz*g_camera.rightZ;
                const float depth = FloorDepth(dx,dz);
                const auto& path = g_enemies[other].path;
                const bool charging = g_enemies[other].walking && std::hypot(path.x,path.z) >= 69.9f &&
                    range <= 1640.f && g_cpu[CpuSlot(other)].closing > 0 &&
                    tekken_force::classic::PressureLine(along,depth,range,along);
                const bool close = charging || tekken_force::classic::CloseFlank(along,depth,range);
                handoff = tekken_force::classic::CanPassTurn(close,turn.chain,EnemyPace().chainLimit,turn.swing) &&
                    tekken_force::classic::CanTakeLead(g_cpu[CpuSlot(other)],EnemyPace(),
                        !g_target || g_target == partner,range);
            }
            if (!handoff) return;
        }
        if (!(interrupted || finished || stalled || lostFocus || handoff)) return;
        // Expanded's opening probe animates for 30 ticks, then the
        // Doctor shifts stance before the lunge. The native lunge
        // needs an additional 12 startup ticks, so reserve 30 ticks
        // here for the stance change. Never lock him through a hit.
        if (finished && !stalled && !lostFocus && g_stage.chapter == 4 &&
            turn.classicAttack == 3650 && turn.attacks == 1 && age < 60) return;
        if (finished && !stalled && !lostFocus && turn.committed && g_stage.Boss() &&
            tekken_force::classic::JinRecovery(g_stage.chapter,GRead32(base,owner+84),
                turn.attacks,turn.command,GRead32(base,player+kLife) < turn.playerLife,unsigned(age))) return;
        // The source can start a string before the private wait expires.
        // Let each TU3 action complete first. Only continue if the original
        // attacker still has the same legal line and the player is upright.
        // An alternate-tick CPU may recover between two decisions. Let
        // it evaluate the same continuation on the next decision tick.
        // Returning a checked clip to idle clears swing.move. Never
        // roll the fallback's continuation a second time at that point.
        if (!turn.directStrike && finished && !stalled && turn.committed && turn.attackObserved &&
            turn.chain < EnemyPace().chainLimit && cpu.partnerDelay < 0 && !cpu.decision) return;
        if (!turn.directStrike && finished && !stalled && !lostFocus && turn.committed && turn.attackObserved && cpu.decision &&
            turn.chain < EnemyPace().chainLimit && cpu.partnerDelay < 0 &&
            !g_wake.waiting && SolidBody(base,player) && GRead8(base,player+kPosture) < kFirstDownedPosture &&
            g_stage.phase == tekken_force::Phase::Fight && (!g_target || owner == g_target))
        {
            const float x = ReadFloat(base,player)-ReadFloat(base,owner);
            const float z = ReadFloat(base,player+8)-ReadFloat(base,owner+8);
            const bool legal = turn.basis.Allows(turn.generation,GRead32(base,owner+kLife),true,
                    x*g_camera.rightX+z*g_camera.rightZ,FloorDepth(x,z),
                    PlayerBlocksApproach(owner,player,x,z,std::hypot(x,z)),kEnemyStrikeRange);
            const bool landed = GRead32(base,player+kLife) < turn.playerLife;
            const bool jinLink = !legal && g_stage.Boss() && turn.basis.life == GRead32(base,owner+kLife) &&
                turn.basis.generation == turn.generation && tekken_force::classic::JinLink(
                    g_stage.chapter,GRead32(base,owner+84),turn.command,turn.attacks,landed,
                    std::hypot(x,z),FloorDepth(x,z),turn.basis.along*(x*g_camera.rightX+z*g_camera.rightZ));
            const bool bearLink = g_stage.Boss() && turn.basis.life == GRead32(base,owner+kLife) &&
                turn.basis.generation == turn.generation && tekken_force::classic::BearLink(
                    g_stage.chapter,GRead32(base,owner+84),turn.command,turn.chain,landed,
                    std::hypot(x,z),FloorDepth(x,z),turn.basis.along*(x*g_camera.rightX+z*g_camera.rightZ));
            if (!legal && !g_stage.Boss() && landed && turn.basis.generation == turn.generation &&
                turn.basis.life == GRead32(base,owner+kLife) &&
                tekken_force::classic::CanRealign(cpu.realign,std::hypot(x,z),FloorDepth(x,z),
                    turn.basis.along*(x*g_camera.rightX+z*g_camera.rightZ)))
            {
                ++cpu.realign;
                return;
            }
            if (((legal || jinLink) && tekken_force::classic::ContinueAttack(EnemyPace(),turn.chain,
                    landed,g_cpuRandom.Draw(4095))) || bearLink)
            {
                if (jinLink) turn.pressureStart = true;
                turn.phase = EnemyPhase::Windup;
                turn.framesLeft = 2;
                turn.committed = false;
                turn.classicAttack = 0;
                turn.followupTick = 0;
                return;
            }
        }
        if (std::getenv("TTT2_TF_DIAG"))
            std::fprintf(stderr,"[tf-turn] tick=%llu released=%d reason=%s delay=%u\n",
                         (unsigned long long)g_cameraTick,g_attackOwner,
                         interrupted ? "interrupted" : finished ? "recovered" : lostFocus ? "focus" :
                         handoff ? "ready partner" : "stalled",
                         g_cpu[CpuSlot(g_attackOwner)].delay);
        auto& released = g_enemies[g_attackOwner];
        released.strikePending = released.committed = false;
        released.followupTick = 0;
        released.basis = {};
        released.classicAttack = 0;
        released.chain = 0;
        released.blocked = 0;
        released.disengageFrames = stalled ? 12u : 0u;
        g_nextAttacker = (unsigned(g_attackOwner) + 1) % kMaxEnemies;
        g_attackOwner = -1;
    }
    if (g_wake.waiting || Defeated(base, player) || GRead8(base, player + kPosture) >= kFirstDownedPosture) return;
    for (unsigned offset = 0; offset < kMaxEnemies; ++offset)
    {
        const unsigned i = (g_nextAttacker + offset) % kMaxEnemies;
        const uint32_t enemy = enemies[i];
        if (!enemy || Defeated(base, enemy) || !GRead32(base, enemy + kOnStage) ||
            g_cameraTick < g_enemies[i].recoverUntil || !CanWalk(base, enemy)) continue;
        auto& incoming = g_enemies[i];
        if (incoming.entering)
        {
            const auto& clock = g_cpu[CpuSlot(i)];
            if (g_stage.Boss() || clock.delay || !clock.decision || !incoming.walking) continue;
            const bool probe = tekken_force::classic::LongProbe(g_stage.chapter,i,
                g_stage.actors[i].rank,incoming.attacks);
            if (probe ? clock.separation > 2110.f :
                (std::hypot(incoming.path.x,incoming.path.z) < 70.f ||
                 (i != incomingRunner && clock.separation > tekken_force::classic::crowRanges[1]))) continue;
        }
        if (std::hypot(ReadFloat(base, enemy) - ReadFloat(base, player),
                       ReadFloat(base, enemy + 8) - ReadFloat(base, player + 8)) > 4500.0f) continue;
        // On Easy and in Normal Backstreets the other CPU may only
        // support. Manual free movement must not freeze all AI.
        if (g_target && enemy != g_target && EnemyPace().offTarget == 4096) continue;
        if (g_cpu[CpuSlot(i)].partnerDelay >= 0) continue;
        g_attackOwner = int(i);
        incoming.entering = false;
        g_turnFrames = 0;
        g_enemies[i].contact = {};
        g_enemies[i].phase = EnemyPhase::Approach;
        g_enemies[i].framesLeft = 0;
        g_enemies[i].disengageFrames = 0;
        break;
    }
}

void UpdateEnemy(PPCContext& ctx, uint8_t* base, uint32_t enemy, uint32_t player,
                 EnemyController& controller, unsigned index)
{
    const auto priorPath = controller.path;
    const bool wasWalking = controller.walking;
    controller.walking = false;
    controller.path = {};
    const unsigned previousBlocks = controller.blocked;
    controller.blocked = 0;
    if (controller.entering || int(index) == g_attackOwner || !CanWalk(base,enemy) || Defeated(base,enemy))
        controller.support = {};
    if (!controller.entryLife) controller.entryLife = GRead32(base, enemy + kLife);
    if (controller.entering && ++controller.entryAge > 1 && !Defeated(base,enemy))
    {
        // 80043314 applies the mob wall on the tick after the scripted
        // +/-5000 spawn. Keep depth independent of the horizontal limit.
        const float x = ReadFloat(base,enemy), z = ReadFloat(base,enemy+8);
        const float offset = (x-g_camera.centerX)*g_camera.rightX + (z-g_camera.centerZ)*g_camera.rightZ
            - g_stage.origin - tekken_force::classic::CameraTrack::WallCenter(g_stage.chapter,int(g_stage.scroll));
        const float shift = std::clamp(offset,-4200.f,4200.f)-offset;
        if (shift) SetFloorPosition(ctx,base,enemy,x+shift*g_camera.rightX,z+shift*g_camera.rightZ);
    }
    if (GRead32(base, enemy + kLife) < controller.entryLife)
    {
        controller.entering = false;
    }
    if (GRead32(base,enemy+kLife) < controller.lastLife) controller.disengageFrames = 0;
    controller.lastLife = GRead32(base,enemy+kLife);
    const bool defeated = Defeated(base, enemy);
    if (g_fullRoster && defeated && GRead32(base, enemy + kOnStage))
    {
        const bool downed = GRead8(base, enemy + kPosture) >= kFirstDownedPosture;
        if (enemy == kPracticeExtra)
        {
            using tekken_force::ExtraDefeat;
            const auto action = controller.extraDefeat.Tick(GRead32(base, enemy + 280),
                GRead32(base, enemy + 212), downed, ExtraInMove(base, kCombotIdle));
            if (action == ExtraDefeat::Fall)
            {
                PPCContext fall = ctx;
                fall.r3.u32 = enemy;
                fall.r4.u32 = kCombotFall;
                __imp__sub_823165C8(fall, base);
            }
            if (action == ExtraDefeat::Remove) GWrite32(base, enemy + kOnStage, 0);
        }
        if (tekken_force::classic::HideDefeat(controller.defeatedFrames, downed))
            GWrite32(base, enemy + kOnStage, 0);
    }
    if (defeated || Defeated(base, player))
    {
        controller.followupTick = 0;
        controller.strikePending = controller.committed = false;
        return;
    }

    // Native target-relative inputs and facing must always refer to the player.
    GWrite32(base, enemy + kOpponent, player);
    const bool ownsTurn = g_attackOwner == int(index) && !controller.entering;
    const bool playerDown = g_wake.waiting || GRead8(base,player+kPosture) >= kFirstDownedPosture;
    const auto& first = g_enemies[0];
    const bool launchPursuit = !g_stage.Boss() && g_attackOwner == 0 && g_stage.Active(3) &&
        tekken_force::classic::LaunchPursuit(g_stage.chapter,g_stage.actors[0].rank,
            first.previousAction,first.attacks,first.againstIdle,
            GRead32(base,player+kLife) < first.playerLife,g_cameraTick-first.strikeTick);
    if (playerDown || !ownsTurn) controller.followupTick = 0;
    // A jump or fall cancels new attacks, but an attack already in flight
    // can still land. Preserve its power through the native swing. Clear
    // the attribution on return to locomotion, before another windup.
    if (ownsTurn && controller.phase == EnemyPhase::Approach && CanWalk(base, enemy))
        controller.classicAttack = 0;
    // A linked swing already in motion may finish over a falling
    // target. Keep its native recovery, cancel all fresh approaches.
    const bool finishingString = controller.committed && controller.swing.move &&
        (controller.swing.followThrough || tekken_force::classic::FallingLink(controller.swing,index == 3,
            controller.chain,GRead32(base,player+kLife) < controller.playerLife));
    if (ownsTurn && playerDown && !finishingString)
    {
        controller.phase = EnemyPhase::Approach;
        if (CanWalk(base, enemy)) controller.classicAttack = 0;
        controller.chain = 0;
        // Expanded pursues a launched player once the kick has recovered.
        // Movement may resume, but no new strike until wake protection ends.
        if (!g_stage.Boss() && CanWalk(base,enemy) && g_cameraTick >= controller.recoverUntil)
        {
            const float dx = ReadFloat(base,player)-ReadFloat(base,enemy);
            const float dz = ReadFloat(base,player+8)-ReadFloat(base,enemy+8);
            const float distance = std::hypot(dx,dz);
            // A standing kick launches its target. Leave room for the
            // get-up before probing, as in the Darkness shoulder pair.
            // Leave room for the final get-up movement. The first
            // Darkness probe starts at about 1540 after the rise.
            const float stop = launchPursuit ? 1710.f : controller.previousAction == 300 ? 1520.f : 1350.f;
            if (distance > stop)
            {
                const float scale = std::min(80.f,distance-stop)/distance;
                controller.path = {scale*(dx*g_camera.rightX+dz*g_camera.rightZ),scale*FloorDepth(dx,dz)};
                MoveOnFloor(ctx,base,enemy,controller.path.x,controller.path.z);
                controller.walking = true;
            }
        }
        controller.contact = {};
        controller.committed = false;
        controller.framesLeft = 0;
        controller.strikePending = false;
        return;
    }
    if (ownsTurn && controller.strikePending && g_stage.chapter == 4 && !controller.attacks) return;
    if (ownsTurn && g_stage.chapter == 4 && controller.committed &&
        controller.classicAttack == 3650 && !playerDown &&
        (controller.attacks == 1 ? !controller.downTick :
            !std::strcmp(MoveName(base,GRead32(base,enemy+280)),"Co_t_slp00")) &&
        GRead32(base,enemy+kLife) == controller.basis.life)
    {
        float step = tekken_force::classic::DoctorStep(unsigned(g_cameraTick-controller.strikeTick));
        const auto axis = controller.approachAxis;
        const auto p = FloorPosition(base,enemy);
        if (controller.attacks > 1)
        {
            const float dx = ReadFloat(base,player)-p.x, dz = ReadFloat(base,player+8)-p.z;
            step = tekken_force::classic::DoctorAdvance(step,dx*axis.x+dz*axis.z,dx*axis.z-dz*axis.x);
        }
        if (step) MoveWithBodyContact(ctx,base,enemy,{p.x+step*axis.x,p.z+step*axis.z});
    }
    if (ownsTurn && g_stage.Boss() && g_stage.chapter == 3 && !playerDown &&
        controller.palmBearing && controller.committed && controller.command == 0xc000 &&
        controller.generation == controller.basis.generation &&
        GRead32(base,enemy+kLife) == controller.basis.life && GRead32(base,player+kLife) == controller.playerLife &&
        tekken_force::classic::PalmStartup(unsigned(g_cameraTick-controller.strikeTick),
            MoveName(base,GRead32(base,enemy+280))))
    {
        const auto axis = controller.approachAxis;
        FaceDirection(base,enemy,axis.x*1000.f,axis.z*1000.f);
    }
    // The long palm travels on its committed axis. Never extend a
    // different native move or steer a missed palm back onto the target.
    if (ownsTurn && g_stage.Boss() && g_stage.chapter == 3 && controller.attacks == 1 &&
        controller.committed && !playerDown && controller.launchRange > 1536.f &&
        controller.command == 0xc000 && GRead32(base,enemy+84) == 13 &&
        GRead32(base,enemy+kLife) == controller.basis.life &&
        !std::strcmp(MoveName(base,GRead32(base,enemy+280)),"He_Gosyouha"))
    {
        const auto axis = controller.approachAxis;
        const auto p = FloorPosition(base,enemy);
        const float gap = (ReadFloat(base,player)-p.x)*axis.x + (ReadFloat(base,player+8)-p.z)*axis.z;
        const float step = std::min(gap-770.f,
            tekken_force::classic::PalmStep(unsigned(g_cameraTick-controller.strikeTick)));
        if (step > 0.f) MoveWithBodyContact(ctx,base,enemy,{p.x+step*axis.x,p.z+step*axis.z});
    }
    if (controller.swing.link && controller.strikePending && ownsTurn) return;
    if (!CanWalk(base, enemy))
    {
        controller.strikePending = false;
        if (ownsTurn && controller.committed && !playerDown &&
            controller.swing.Matches(GRead32(base,enemy+280),controller.generation,
                GRead32(base,enemy+kLife),GRead8(base,enemy+kPosture)))
        {
            const auto age = unsigned(g_cameraTick-controller.strikeTick);
            const bool landed = GRead32(base,player+kLife) < controller.playerLife;
            float step = tekken_force::classic::StrikeTravel(controller.swing.action,
                age,landed,controller.dashStart,controller.chain > 1,g_stage.actors[index].rank,controller.launchRange);
            if (g_stage.chapter == 3 && index == 3 && !g_stage.actors[index].rank && !controller.againstIdle)
                step -= tekken_force::classic::BreakOff(controller.swing.action,controller.chain,
                                                       controller.launchRange,age);
            if (g_stage.chapter == 0 && !index && !g_stage.Active(3))
            {
                if (controller.swing.action == 296 && landed && age >= 19) step = 0.f;
                step -= tekken_force::classic::SoloBackstep(controller.swing.action,controller.launchRange,age);
            }
            // Motion is on the launch axis, never attracted to a moving
            // target. The floor and every other body still block travel.
            const float dx = ReadFloat(base,player)-ReadFloat(base,enemy);
            const float dz = ReadFloat(base,player+8)-ReadFloat(base,enemy+8);
            const auto axis = controller.approachAxis;
            const float reach = dx*axis.x + dz*axis.z;
            if (controller.againstIdle && std::abs(dx*axis.z-dz*axis.x) < 680.f)
            {
                step = tekken_force::classic::GuardStep(controller.swing.action,age,reach,step);
                if (index == 3 && controller.swing.action == 355 && g_stage.chapter == 3 &&
                    !g_stage.actors[index].rank && !controller.swing.contact)
                    step += tekken_force::classic::LowApproach(controller.launchRange,age);
                if (controller.swing.action == 353 && controller.swing.contact && !landed &&
                    age >= 19 && age <= 43 && reach < 1660.f) step = -19.f;
            }
            if (step < 0 || (step > 0 && reach > 770.f && std::abs(dx*axis.z-dz*axis.x) < 680.f))
            {
                const float travel = step < 0 ? step : std::min(step,reach-770.f);
                const auto p = FloorPosition(base,enemy);
                MoveWithBodyContact(ctx,base,enemy,{p.x+travel*axis.x,p.z+travel*axis.z});
            }
        }
        controller.contact = {};
        // Some roster commands enter a stance or return straight to idle.
        // They cannot extend a string without a native attack window.
        const auto shapes = GRead8(base,enemy+890);
        if (controller.committed && shapes && shapes <= 4) controller.attackObserved = true;
        // During the seven-tick native input window, only the original
        // uninterrupted move may accept the second command.
        if (controller.followupTick)
        {
            const auto move = GRead32(base,enemy+280);
            if (!controller.committedMove) controller.committedMove = move;
            if (controller.committedMove != move || GRead8(base,enemy+kPosture) >= kFirstDownedPosture)
                controller.followupTick = 0;
        }
        return;
    }
    const float x = ReadFloat(base, player) - ReadFloat(base, enemy);
    const float z = ReadFloat(base, player + 8) - ReadFloat(base, enemy + 8);
    const float along = x * g_camera.rightX + z * g_camera.rightZ;
    const float depth = FloorDepth(x, z);
    const float range = std::hypot(along, depth);
    const auto& cpu = g_cpu[CpuSlot(index)];
    const bool carry = g_fullRoster && !cpu.decision;
    const float previousSpeed = std::hypot(priorPath.x,priorPath.z);
    const bool ready = !cpu.delay && cpu.partnerDelay < 0;
    controller.consecutiveRun = wasWalking && previousSpeed >= 69.9f ? controller.consecutiveRun + 1 : 0;
    const bool dash = ready && !g_stage.Boss() && controller.consecutiveRun;
    const bool arriving = controller.entering && dash && g_attackOwner < 0 && !playerDown;
    const int rank = g_stage.actors[index].rank;
    const unsigned otherSlot = index == 3 ? 0u : 3u;
    const bool paired = !controller.committed && !g_stage.Boss() && !controller.entering &&
        !playerDown && !controller.disengageFrames && g_stage.Active(otherSlot);
    const float reserve = paired ? tekken_force::classic::ReserveSpacing(g_stage.chapter,rank,index == 3,
        controller.attacks,g_enemies[otherSlot].attacks,ownsTurn,cpu) : 0.f;
    const float spacing = reserve ? reserve : paired && !index && controller.attacks ?
        tekken_force::classic::LeadSpacing(g_stage.chapter,rank,cpu.delay) : 0.f;
    const bool longProbe = !g_stage.Boss() &&
        tekken_force::classic::LongProbe(g_stage.chapter,index,rank,controller.attacks);
    // During the later Fortress long kick the partner runs through
    // the outside lane. Finish that crossing while the lead still
    // holds the attack, without steering through the player.
    const auto& opening = g_enemies[0];
    const bool crossing = controller.entering && index == 3 && rank >= 2 &&
        !g_stage.Boss() && g_stage.chapter == 3 && !playerDown && g_stage.Active(0) &&
        g_attackOwner == 0 && opening.committed && opening.swing.action == 3812 &&
        !controller.attacks && !previousBlocks && range < 1800.f && std::abs(depth) > 820.f;
    if (controller.entering && !crossing && range < tekken_force::classic::crowRanges[0])
        controller.entering = false;
    if (!carry && !controller.committed && (!ownsTurn || controller.phase != EnemyPhase::Windup ||
                                  controller.basis.along*along > 0))
        FaceForStrike(base,enemy,player);
    if (ownsTurn && controller.phase == EnemyPhase::Recover)
    {
        if (controller.framesLeft) --controller.framesLeft;
        else if (cpu.realign && !carry && controller.committed && !controller.strikePending)
        {
            const auto offset = tekken_force::ApproachOffset(along,depth,kEnemyApproachGap,
                PlayerBlocksApproach(enemy,player,x,z,range));
            const float scale = std::min(1.f,38.f/std::max(1.f,std::hypot(offset.x,offset.z)));
            controller.path = {offset.x*scale,offset.z*scale};
            MoveOnFloor(ctx,base,enemy,controller.path.x,controller.path.z);
            controller.walking = true;
        }
        return;
    }
    if (ownsTurn && controller.phase == EnemyPhase::Windup)
    {
        if (controller.framesLeft && --controller.framesLeft) return;
        if (carry) return;
        controller.phase = EnemyPhase::Recover;
        controller.framesLeft = 1; // the native attack supplies recovery
        controller.strikePending = true;
        return;
    }
    // 80059BBC keeps only the last direction on alternate CPU ticks
    // and during a partner hold. A newly installed actor has no direction.
    if (controller.entering && (!carry || wasWalking || (controller.approachAge && cpu.partnerHold < 0)))
        ++controller.approachAge;
    if (g_cameraTick < controller.recoverUntil) return;
    const bool wideEntry = controller.entering && index == 3 && !rank && !g_stage.Boss() &&
        !playerDown && g_stage.chapter == 3 && g_attackOwner == 0 && opening.againstIdle &&
        opening.committed && (opening.swing.action == 3812 ||
        (opening.swing.action == 296 && opening.swing.contact)) &&
        opening.playerLife == GRead32(base,player+kLife) && !controller.attacks;
    tekken_force::classic::OutsidePass pass{};
    if (index == 3 && rank == 2 && g_stage.chapter == 3 && !g_stage.Boss() &&
        controller.attacks && !controller.entering && !controller.disengageFrames &&
        (g_attackOwner == 0 || g_attackOwner < 0) && g_stage.Active(0))
    {
        const auto lead = Enemies(base)[0];
        if (SolidBody(base,lead))
        {
            const float dx = ReadFloat(base,lead)-ReadFloat(base,player);
            const float dz = ReadFloat(base,lead+8)-ReadFloat(base,player+8);
            const float floor = FloorDepth(ReadFloat(base,player)-g_camera.centerX,
                                           ReadFloat(base,player+8)-g_camera.centerZ);
            pass = tekken_force::classic::PassBehind(-along,-depth,
                dx*g_camera.rightX+dz*g_camera.rightZ,floor,tekken_force::kArenaHalfDepth,priorPath.x);
        }
    }
    // Carry only the existing direction through a close crossing.
    // A partner hold cannot issue a new direction or an attack.
    const bool withdrawing = tekken_force::classic::CarryWithdrawal(reserve,range,
        along*priorPath.x+depth*priorPath.z);
    const bool brake = reserve && along*priorPath.x+depth*priorPath.z < 0.f && !withdrawing;
    if (carry && (!wasWalking || (pass.active ? !pass.Carry(priorPath.x,priorPath.z) :
        brake || (range <= kEnemyStrikeRange && !withdrawing))))
    {
        if (ownsTurn) controller.blocked = previousBlocks;
        return;
    }
    float forward, across;
    bool advance = false, orbit = false;
    if (carry)
    {
        forward = priorPath.x;
        across = priorPath.z;
        // During a held sidestep, stop once the partner clears the
        // outside lane. Repeating the full step runs it into the wall.
        if (controller.entering && index == 3 && !rank && !g_stage.Boss() &&
            g_stage.chapter == 3 && cpu.partnerHold >= 0 && std::abs(forward) < 1.f &&
            depth*across < 0 && std::abs(depth) >= 1220.f) return;
    }
    else if (pass.active)
    {
        forward = pass.x;
        across = pass.z;
    }
    else if (spacing && range > 0.f && range < spacing + 75.f && !controller.disengageFrames)
    {
        // Back off along the current line instead of crossing a live
        // attack. Limit the retreat to a walk even when crowded.
        const float step = std::clamp(spacing-range,0.f,35.f);
        if (!step) return;
        controller.path = {-along*step/range,-depth*step/range};
        MoveOnFloor(ctx,base,enemy,controller.path.x,controller.path.z);
        controller.walking = true;
        return;
    }
    else if (ownsTurn || controller.entering || arriving)
    {
        const bool contact = ownsTurn && PlayerBlocksApproach(enemy, player, x, z, range);
        const bool anticipate = dash && !index && g_stage.chapter == 3 && !cpu.strikes &&
            g_stage.actors[index].rank < 2 && g_target == enemy && !g_controls.freeMovement &&
            tekken_force::classic::DashWindup(range,kEnemyStrikeRange,cpu.closing,previousSpeed);
        const bool probing = longProbe && ready && cpu.decision &&
            tekken_force::classic::LongLine(along,depth,range,along);
        const bool stepping = !g_stage.Boss() && !index && rank >= 2 && !controller.attacks &&
            ready && cpu.decision && cpu.closing > 0 && tekken_force::classic::CloseFlank(along,depth,range);
        const bool pursuit = !g_stage.Boss() && controller.previousAction == 300 &&
            ((!index && launchPursuit) || (g_cameraTick <= controller.previousUntil && !CanWalk(base,player))) &&
            tekken_force::classic::PressureLine(along,depth,range,along);
        if (pursuit && ownsTurn && range <= 1560.f && !ready) return;
        const bool running = probing || stepping || (pursuit && ready && range <= 1640.f) || (dash && cpu.decision && range <= 1640.f &&
            cpu.closing > 0 && tekken_force::classic::PressureLine(along,depth,range,along));
        // After his dive the Doctor can come to rest alongside the
        // player. Allow a fresh turn there instead of walking in place.
        const bool flank = (!g_stage.Boss() || tekken_force::classic::GateTurn(
            g_stage.chapter,controller.attacks,previousBlocks,GRead32(base,enemy+84))) &&
            cpu.strikes + g_cpu[1-CpuSlot(index)].strikes &&
            (tekken_force::classic::CloseFlank(along,depth,range) ||
             (g_stage.chapter == 3 && tekken_force::classic::CrossingTurn(index == 3,
                 rank,controller.attacks,along,depth,range)));
        if (ownsTurn && (running || flank || (tekken_force::StrikeAligned(depth) &&
            (range <= kEnemyStrikeRange || contact || anticipate))))
        {
            if (!running && !anticipate && !controller.contact.Ready(range <= kEnemyStrikeRange, contact)) return;
            controller.contact = {};
            const bool focused = !g_target || g_target == enemy;
            if (cpu.delay || cpu.partnerDelay >= 0) return;
            controller.cpuRoll = focused ? 0u : g_cpuRandom.FocusRoll();
            if (!cpu.CanStart(EnemyPace(),focused,controller.cpuRoll)) return;
            controller.basis = {controller.generation,along,GRead32(base,enemy+kLife)};
            controller.phase = EnemyPhase::Windup;
            controller.longStart = probing;
            controller.dashStart = dash;
            controller.pressureStart = running || flank;
            if (g_stage.Boss())
            {
                const auto setup = tekken_force::classic::GateSetup(g_stage.chapter,GRead32(base,enemy+84),
                    controller.attacks,controller.command,GRead32(base,player+kLife) < controller.playerLife,
                    controller.launchRange,unsigned(g_cameraTick-controller.strikeTick));
                if (setup)
                {
                    controller.framesLeft = setup;
                    return;
                }
            }
            if (running || (g_stage.Boss() && tekken_force::classic::GateStarter(
                    g_stage.chapter,GRead32(base,enemy+84),controller.attacks)))
            {
                controller.phase = EnemyPhase::Recover;
                controller.framesLeft = 0;
                controller.strikePending = true;
                return;
            }
            // Let the native strike supply its own startup. A short
            // anticipation retains the TTT2 guard and wake-up window.
            const bool crouch = !g_stage.Boss() && !index && !cpu.strikes &&
                (tekken_force::classic::CrowMove(range,0,g_stage.chapter,true) == 353 ||
                 (g_stage.chapter == 2 && rank == 1 && !g_bodyMotion[0].walkIntent));
            controller.framesLeft = anticipate ? 1u : flank ? 2u :
                tekken_force::classic::Anticipation(g_run.difficulty,g_stage.chapter,g_stage.Boss(),crouch);
            // The Darkness guard observation has another short pause
            // before the crouching approach, absent against a walk.
            if (crouch && !anticipate && !flank && g_stage.chapter == 2)
                controller.framesLeft += tekken_force::classic::Anticipation(g_run.difficulty,g_stage.chapter);
            return;
        }
        controller.contact = {};
        const auto approach = tekken_force::ApproachOffset(along, depth, kEnemyApproachGap, contact);
        forward = ownsTurn ? approach.x : along;
        across = ownsTurn ? approach.z : depth;
        if (controller.entering && !g_stage.Boss())
        {
            const unsigned other = index == 3 ? 0u : 3u;
            const auto partner = Enemies(base)[other];
            if (g_stage.Active(other) && SolidBody(base,partner))
            {
                const float dx = ReadFloat(base,player)-ReadFloat(base,partner);
                const float dz = ReadFloat(base,player+8)-ReadFloat(base,partner+8);
                const float playerDepth = FloorDepth(ReadFloat(base,player)-g_camera.centerX,
                                                     ReadFloat(base,player+8)-g_camera.centerZ);
                const float lane = tekken_force::classic::EntryLane(along,dx*g_camera.rightX+dz*g_camera.rightZ,
                    depth,FloorDepth(dx,dz),playerDepth,tekken_force::kArenaHalfDepth,index == 3);
                across += lane;
                // A blocked entrant can still step around its partner.
                if (lane && previousBlocks && std::abs(across) > 35.f) forward = 0.f;
            }
        }
    }
    else
    {
        // Follow a retreating player, but hold when close so waiting enemies do
        // not continually back away from the player's attacks.
        if (range > 1550.0f) controller.disengageFrames = 0;
        if (controller.disengageFrames) --controller.disengageFrames;
        const bool screen = index == 3 && !g_stage.Boss() && g_stage.chapter == 3 && !rank &&
            g_attackOwner == 0 && controller.againstIdle && controller.previousAction == 355 &&
            range < 1100.f && g_cameraTick <= controller.previousUntil;
        // A low that hit a standing defender can leave its attacker in
        // front of the lead's next mid. Do not sidestep it automatically.
        if (screen && cpu.delay && !controller.disengageFrames) return;
        // When an earlier attacker is standing between the new lead
        // and the player, rotate it aside. Never let a waiting body
        // freeze a ready partner behind it at short range.
        if (!g_stage.Boss() && g_attackOwner >= 0 && g_turnFrames >= 4 &&
            g_enemies[g_attackOwner].phase == EnemyPhase::Approach && !controller.disengageFrames &&
            !g_cpu[CpuSlot(g_attackOwner)].delay && !playerDown)
        {
            const auto lead = Enemies(base)[g_attackOwner];
            if (SolidBody(base,lead))
            {
                const float dx = ReadFloat(base,lead)-ReadFloat(base,player);
                const float dz = ReadFloat(base,lead+8)-ReadFloat(base,player+8);
                const float ahead = dx*g_camera.rightX+dz*g_camera.rightZ;
                const float side = FloorDepth(dx,dz);
                const float floor = FloorDepth(ReadFloat(base,enemy)-g_camera.centerX,
                                               ReadFloat(base,enemy+8)-g_camera.centerZ);
                const float steer = tekken_force::classic::ClearLane(-along,-depth,ahead,side,
                    floor,tekken_force::kArenaHalfDepth,index == 3);
                if (steer)
                {
                    controller.path = {-side*steer*54.f,ahead*steer*54.f};
                    MoveOnFloor(ctx,base,enemy,controller.path.x,controller.path.z);
                    controller.walking = true;
                    return;
                }
            }
        }
        const bool outside = g_stage.chapter == 3 && !g_stage.Boss() && index == 3 && rank >= 2 &&
            controller.attacks && g_stage.Active(0) && (g_attackOwner == 0 || g_attackOwner < 0);
        if (range < 900.0f && !controller.disengageFrames && !outside) return;
        // Stagger the screen columns as well as the floor quadrants, so the
        // waiting fighters do not form two overlapping silhouettes.
        const float playerDepth = FloorDepth(ReadFloat(base, player) - g_camera.centerX,
                                              ReadFloat(base, player + 8) - g_camera.centerZ);
        const auto enemies = Enemies(base);
        unsigned occupancy = 0;
        std::array<tekken_force::SupportSpot,4> occupied{};
        for (unsigned j=0; j<enemies.size(); ++j)
        {
            const auto other = enemies[j];
            if (j == index || !SolidBody(base,other)) continue;
            occupancy |= 1u << j;
            const float dx = ReadFloat(base,other)-ReadFloat(base,player);
            const float dz = ReadFloat(base,other+8)-ReadFloat(base,player+8);
            occupied[j] = g_enemies[j].support;
            if (occupied[j].index < 0 || int(j) == g_attackOwner)
                occupied[j] = {{dx*g_camera.rightX+dz*g_camera.rightZ,FloorDepth(dx,dz)},0};
        }
        if (controller.support.index < 0 || occupancy != controller.occupancy ||
            controller.lead != g_attackOwner || previousBlocks == 12)
        {
            controller.support = tekken_force::ChooseSupport({-along,-depth},playerDepth,
                controller.support.index,occupied);
            controller.occupancy = occupancy;
            controller.lead = g_attackOwner;
        }
        const bool cover = !index && g_attackOwner == 3 && g_stage.chapter == 3 &&
            !rank && g_enemies[3].previousAction == 355 && g_enemies[3].againstIdle &&
            cpu.partnerHold <= 0 && cpu.delay <= 90;
        const bool afterSweep = index == 3 && g_attackOwner == 0 &&
            tekken_force::classic::CoverSweep(g_stage.chapter,rank,controller.attacks,
                controller.previousAction,opening.attacks);
        advance = !g_stage.Boss() && g_attackOwner >= 0 && !controller.disengageFrames &&
            (!g_target || g_target == enemy || EnemyPace().offTarget < 4096) &&
            (cover || (index == 3 && launchPursuit) || tekken_force::classic::PrepareFlank(cpu,!afterSweep));
        // When the last jab of a long string is committed, close the
        // remaining half-step before the first available decision.
        const bool takingOver = advance && g_enemies[g_attackOwner].chain >= 4 &&
            g_enemies[g_attackOwner].swing.action == 295;
        // Keep an outside partner on the other side of the lead
        // after a hit, even if knockback briefly changes sides.
        const float side = outside ? -occupied[0].offset.x : -along;
        const float outsideGap = tekken_force::classic::OutsideGap(rank,cpu);
        orbit = outside && !controller.disengageFrames &&
            (side*along > 0.f || (rank == 3 && range < outsideGap));
        // The lead follows a low kick in the same lane, about a
        // body behind the low attacker. If the latter is still in
        // the way the ordinary melee query can catch both bodies.
        const float entryGap = cover ? 1250.f : takingOver ? 620.f : 850.f;
        const float waitAlong = advance ? std::copysign(entryGap,side) :
            outside ? std::copysign(outsideGap,side) : controller.support.offset.x;
        // Leave a full body width beside the lead. Use the open side
        // of the floor when the current lane ends against the wall.
        float lane = advance && cover ? std::clamp(occupied[3].offset.z,-610.f,610.f) :
            advance ? std::copysign(610.f,-depth) :
            outside ? std::copysign(1010.f,-depth) : controller.support.offset.z;
        if (advance && std::abs(playerDepth+lane) > tekken_force::kArenaHalfDepth) lane = -lane;
        const float waitDepth = std::clamp(playerDepth + lane,
            -tekken_force::kArenaHalfDepth,tekken_force::kArenaHalfDepth) - playerDepth;
        forward = along + waitAlong;
        across = depth + waitDepth;
        // Orbit toward a free quadrant instead of crossing through the player.
        const float currentAngle = std::atan2(-along,-depth);
        const float goalAngle = std::atan2(waitAlong,waitDepth);
        const float turn = std::remainder(goalAngle-currentAngle,2.0f*std::numbers::pi_v<float>);
        if (controller.disengageFrames && range < 1550.0f)
        {
            forward = -along;
            across = -depth;
        }
        else if (range > 0.f && range < 2600.0f && std::abs(turn) > .25f &&
                 !(advance && cover && range >= 1450.f))
        {
            const float direction = turn > 0.0f ? 1.0f : -1.0f;
            const float radial = std::clamp(std::hypot(waitAlong,waitDepth)-range,-180.0f,180.0f);
            forward = (-depth/range)*direction*650.0f + (-along/range)*radial;
            across = (along/range)*direction*650.0f + (-depth/range)*radial;
        }
    }
    if (wideEntry)
    {
        const float floor = FloorDepth(ReadFloat(base,player)-g_camera.centerX,
                                       ReadFloat(base,player+8)-g_camera.centerZ);
        const float lane = tekken_force::classic::GuardLane(floor,tekken_force::kArenaHalfDepth);
        const float x = along - std::copysign(1200.f,along);
        const float z = depth + lane;
        if (carry)
        {
            if (forward*x + across*z <= 0.f || std::hypot(x,z) < 45.f) return;
        }
        else
        {
            forward = x;
            across = z;
        }
    }
    if (crossing && !carry)
    {
        const float facing = std::copysign(1.f,opening.basis.along);
        forward = along + facing*(rank == 3 ? 680.f : 120.f);
        across = depth - std::copysign(rank == 3 ? 1280.f : 980.f,depth);
    }
    const float distance = std::hypot(forward, across);
    if (distance < (carry ? 1.f : 35.f)) return;
    // The supporting fighter also breaks the initial dash. Otherwise
    // it overtakes the lead just as the long kick comes into range.
    const bool holdingLane = controller.entering && index == 3 && rank >= 2 && !g_stage.Boss() &&
        g_stage.Active(0) && g_enemies[0].entering && range < 3100.f &&
        tekken_force::classic::LongProbe(g_stage.chapter,0,g_stage.actors[0].rank,g_enemies[0].attacks);
    const bool braking = controller.entering && longProbe && ready && range < 3100.f;
    // A blocked opening leaves the supporting soldier further out
    // than a hit. Let it finish the closing run on the next decision.
    // The normal partner hold, floor sweep and attack wait still apply.
    const auto& lead = g_enemies[0];
    const bool guardEntry = controller.entering && index == 3 && !g_stage.Boss() &&
        g_attackOwner == 0 && lead.swing.contact && lead.playerLife == GRead32(base,player+kLife) &&
        range > tekken_force::classic::crowRanges[0] && controller.approachAge >= 38;
    const bool pursuit = controller.entering && index == 3 && !g_stage.Boss() &&
        g_attackOwner == 0 && lead.committed && !playerDown &&
        tekken_force::classic::PursueString(g_stage.chapter,rank,lead.chain,cpu.delay,lead.againstIdle,range);
    const bool catchUp = paired && ownsTurn && index == 3 && rank >= 2 &&
        ((controller.attacks && tekken_force::classic::PursueFlank(g_turnFrames,cpu,kEnemyStrikeRange)) ||
         tekken_force::classic::RunIntoMid(g_stage.chapter,rank,controller.attacks,lead.attacks,range,cpu.delay));
    const float speed = carry ? distance : pass.active ? 78.f : catchUp ? 78.f : crossing ? (rank == 3 ? 78.f : 44.f) :
        holdingLane ? 6.f : braking ? 13.f : pursuit ? 96.f : wideEntry ? 84.f :
        guardEntry ? 72.f : controller.entering ?
        tekken_force::classic::EntrySpeed(controller.approachAge,range,g_stage.Boss(),g_stage.chapter,ready) :
        (ownsTurn || arriving) ? tekken_force::classic::CloseSpeed(g_run.difficulty,range,dash && range > kEnemyStrikeRange) :
        advance ? 70.f : orbit ? 54.f : tekken_force::classic::SupportSpeed(range,kEnemyStep);
    if (!speed) return;
    const float scale = std::min(1.0f, speed / distance);
    controller.path = {forward * scale, across * scale};
    if (!carry && previousBlocks && !controller.entering)
    {
        // Slide on the floor before retrying pressure. At the strip boundary
        // choose the inward tangent. Keep one handedness away from the edge.
        const float lane = FloorDepth(ReadFloat(base,enemy)-g_camera.centerX,
                                      ReadFloat(base,enemy+8)-g_camera.centerZ);
        const float sign = std::abs(lane) > 780.f ? std::copysign(1.f,-lane*forward) :
            (index & 1 ? 1.f : -1.f);
        controller.path = {-sign * across * scale,sign * forward * scale};
    }
    const auto start = FloorPosition(base,enemy);
    MoveOnFloor(ctx, base, enemy, controller.path.x, controller.path.z);
    const auto end = FloorPosition(base,enemy);
    controller.walking = std::hypot(end.x-start.x,end.z-start.z) >= 1.f;
    controller.blocked = controller.walking ? 0 : previousBlocks + 1;
}

std::array<float,3> CameraTorso(uint8_t* base, uint32_t fighter)
{
    const float height = GRead8(base,fighter+kPosture) >= kFirstDownedPosture ? 450.f : 1100.f;
    return {ReadFloat(base,fighter),ReadFloat(base,fighter+4)+height,ReadFloat(base,fighter+8)};
}

void PlaceClassicCamera(int chapter, uint8_t* base, uint32_t player)
{
    const float rx = g_camera.rightX, rz = g_camera.rightZ;
    const float projectionY = std::bit_cast<float>(g_camera.projection[5]);
    auto pose = g_stage.camera.View(chapter,
        {g_camera.followX + g_stage.scroll * rx, g_camera.floorY, g_camera.followZ + g_stage.scroll * rz},
        rx, rz, tekken_force::kCameraBaseDistance * g_camera.pullback, projectionY);
    if (player && GRead32(base,player+kOnStage))
    {
        // A fresh attacker can arrive while the lock is empty. Give
        // nearby threats priority over the approaching second soldier.
        const auto torso = CameraTorso(base,player);
        std::array<float,3> second{}, flank{};
        uint32_t primary = 0;
        float weight = 0, flankWeight = 0;
        if (g_stage.phase == tekken_force::Phase::Fight && !Defeated(base,player))
        {
            const auto actors = Enemies(base);
            const uint32_t owner = unsigned(g_attackOwner) < actors.size() ? actors[g_attackOwner] : 0;
            for (const uint32_t opponent : {owner,g_target,actors[0],actors[3]})
            {
                if (primary == opponent || !SolidBody(base,opponent)) continue;
                const auto point = CameraTorso(base,opponent);
                const float w = g_camera.framing.ApproachWeight(
                    std::hypot(point[0]-torso[0],point[2]-torso[2]));
                if (w <= 0) continue;
                if (w > weight)
                {
                    flank = second;
                    flankWeight = weight;
                    primary = opponent;
                    second = point;
                    weight = w;
                }
                else if (w > flankWeight) { flank = point; flankWeight = w; }
            }
        }
        g_camera.framing.Apply(pose,torso,
            std::bit_cast<float>(g_camera.projection[0]),projectionY,
            primary ? &second : nullptr,flankWeight > 0 ? &flank : nullptr,weight,flankWeight);
    }
    g_camera.eye = pose.eye;
    g_camera.target = pose.target;
    g_camera.up = pose.up;
}

void PrepareCamera(uint8_t* base, uint32_t camera, uint32_t player, uint32_t dummy)
{
    const float x0 = ReadFloat(base, player), x1 = ReadFloat(base, dummy);
    const float z0 = ReadFloat(base, player + 8), z1 = ReadFloat(base, dummy + 8);
    const float separation = std::hypot(x1 - x0, z1 - z0);
    const float projectionX = ReadFloat(base, camera + kProjectionOffset);
    // Default Position places the fighters 2 m apart. Wait for the stage and
    // the normal perspective projection before taking the encounter's origin.
    if (!(separation > 1950.0f && separation < 2050.0f && projectionX > 0.5f && projectionX < 5.0f)) return;
    g_camera.centerX = (x0 + x1) * 0.5f;
    g_camera.centerZ = (z0 + z1) * 0.5f;
    g_camera.rightX = (x1 - x0) / separation;
    g_camera.rightZ = (z1 - z0) / separation;
    const float startX = FullRosterRequested(base) && !TekkenForceLegacyCamera()
        ? tekken_force::Stage::StartX(g_run.chapter) : 0.f;
    g_camera.followX = x0 - startX * g_camera.rightX;
    g_camera.followZ = z0 - startX * g_camera.rightZ;
    g_camera.initialAlong = x0*g_camera.rightX + z0*g_camera.rightZ - startX;
    g_camera.horizontal.Reset(g_camera.initialAlong);
    const float floorY = (ReadFloat(base, player + 4) + ReadFloat(base, dummy + 4)) * 0.5f;
    g_camera.floorY=floorY;
    for (unsigned i = 0; i < g_camera.projection.size(); ++i)
        g_camera.projection[i] = GRead32(base, camera + kProjectionOffset + i * 4);
    g_camera.framing = {};
    if (FullRosterRequested(base) && !TekkenForceLegacyCamera() && !TekkenForceStationaryCamera())
        PlaceClassicCamera(g_run.chapter,base,0); // Wait for the first simulation tick to adjust the view.
    else
    {
        const float fx = -g_camera.rightZ, fz = g_camera.rightX;
        const float distance = tekken_force::kCameraBaseDistance * g_camera.pullback;
        const float rise = tekken_force::kCameraBaseRise * g_camera.pullback;
        g_camera.target = { x0, floorY + tekken_force::kCameraAimHeight*g_camera.pullback, z0 };
        g_camera.eye = { x0 + fx * distance, g_camera.target[1] + rise, z0 + fz * distance };
        g_camera.up = { 0.0f, 1.0f, 0.0f };
    }
    for (unsigned i = 0; i < g_camera.lens.size(); ++i)
        g_camera.lens[i] = GRead32(base, camera + 64 + i * 4);
    if (std::getenv("TTT2_TF_DIAG"))
        std::fprintf(stderr, "[tf-camera] chapter=%d projection=%.5f/%.5f pullback=%.3f\n",
            g_run.chapter, projectionX, std::bit_cast<float>(g_camera.projection[5]), g_camera.pullback);
    g_camera.ready = true;
}

void UpdateCameraFollow(uint8_t* base)
{
    if (TekkenForceStationaryCamera()) return;
    if (g_fullRoster && !TekkenForceLegacyCamera())
    {
        // Project the same script coordinate used for spawns onto this
        // arena's native floor. Repeated camera publications are idempotent.
        auto& view = g_camera.horizontal;
        if (view.lastTick == g_cameraTick) return;
        view.lastTick = g_cameraTick;
        const float center = g_camera.initialAlong + g_stage.scroll;
        const float step = center-view.center;
        view.center = center;
        view.velocity = step;
        view.mode = g_stage.mode == 1 ? tekken_force::FollowMode::Hold :
            g_stage.Boss() ? tekken_force::FollowMode::Pursuit : tekken_force::FollowMode::Advance;
        PlaceClassicCamera(g_stage.chapter,base,PlayerFighter(base));
        return;
    }
    if (!TekkenForceLegacyCamera())
    {
        float targetOffset = 0.0f;
        if (NativeDuelLocomotion())
        {
            int horizontal, depth;
            TekkenForceReadMoveAxes(horizontal, depth);
            const uint32_t player = PlayerFighter(base);
            targetOffset = (ReadFloat(base, g_target) - ReadFloat(base, player)) * g_camera.rightX +
                           (ReadFloat(base, g_target + 8) - ReadFloat(base, player + 8)) * g_camera.rightZ;
            if (horizontal * targetOffset <= 0 || (!NativeWalk(base,player) &&
                !tekken_force::ForwardRun(MoveName(base,GRead32(base,player+280)))))
                targetOffset = 0.0f;
        }
        const uint32_t player = PlayerFighter(base);
        auto input = g_camera.input;
        input.sprint &= g_stage.phase == tekken_force::Phase::Advance && CanWalk(base, player);
        input.remaining = g_stage.gate - ((ReadFloat(base,player)-g_camera.centerX)*g_camera.rightX +
                                         (ReadFloat(base,player+8)-g_camera.centerZ)*g_camera.rightZ);
        input.combat = g_stage.phase == tekken_force::Phase::Fight && !input.accepted &&
            !(NativeDuelLocomotion() && NativeWalk(base,player));
        const float delta=g_camera.horizontal.Update(g_cameraTick, targetOffset, input);
        const float dx=delta*g_camera.rightX,dz=delta*g_camera.rightZ;
        g_camera.eye[0]+=dx;g_camera.eye[2]+=dz;
        g_camera.target[0]+=dx;g_camera.target[2]+=dz;
        return;
    }
    const uint32_t player = PlayerFighter(base);
    if (player)
    {
        const float x = ReadFloat(base, player), z = ReadFloat(base, player + 8);
        // Follow arena travel without changing the stage-relative movement axes.
        const float dx = (x - g_camera.followX) * 0.20f, dz = (z - g_camera.followZ) * 0.20f;
        g_camera.followX += dx;
        g_camera.followZ += dz;
        g_camera.eye[0] += dx; g_camera.eye[2] += dz;
        g_camera.target[0] += dx; g_camera.target[2] += dz;
    }
}

void ApplyCameraPose(uint8_t* base, uint32_t camera)
{
    for (unsigned i = 0; i < g_camera.lens.size(); ++i)
        GWrite32(base, camera + 64 + i * 4, g_camera.lens[i]);
    for (unsigned i = 0; i < g_camera.projection.size(); ++i)
        GWrite32(base, camera + kProjectionOffset + i * 4, g_camera.projection[i]);
    for (unsigned i = 0; i < 3; ++i)
    {
        WriteFloat(base, camera + 0x10 + 4 * i, g_camera.eye[i]);
        WriteFloat(base, camera + 0x20 + 4 * i, g_camera.target[i]);
        WriteFloat(base, camera + 0x30 + 4 * i, g_camera.up[i]);
    }
}

bool ExtraActive(uint8_t* base)
{
    return g_fullRoster && InPractice(base) && GRead32(base, kPracticeExtra + kOnStage);
}

uint32_t CallOnFighter(const PPCContext& ctx, uint8_t* base, PPCFunc* function, uint32_t fighter, uint32_t opponent = 0)
{
    PPCContext call = ctx;
    call.r3.u32 = fighter;
    call.r4.u32 = opponent;
    function(call, base);
    return call.r3.u32;
}
}

// Practice initializes its settings here and then copies them to the pause menu.
PPC_FUNC(sub_823A70F0)
{
    const uint32_t settings = ctx.r3.u32;
    __imp__sub_823A70F0(ctx, base);
    if (!Enabled()) return;

    // Use the Freestyle input path and its native nonlethal ground recovery.
    // Practice can otherwise load action settings from the previous session.
    GWrite32(base, settings, 0);      // Freestyle
    GWrite32(base, settings + 4, 0);  // Action Settings 1: Stand
    GWrite32(base, settings + 8, 0);  // Action Settings 2: Off
    GWrite32(base, settings + 12, 5); // Action on the Floor: Stand Up

    // TU3 HUD Information, in menu order. Keep the native health gauges.
    GWrite32(base, settings + 56, 0); // Damage Info 1
    GWrite32(base, settings + 60, 0); // Damage Info 2
    GWrite32(base, settings + 64, 0); // Combo Info
    GWrite32(base, settings + 68, 0); // Hit Info
    GWrite32(base, settings + 72, 0); // Attack Properties

    // TU3's own Battle Position selector (sub_823AD198) stores 1 for Default
    // Position and sets the position-reset bit on the Practice controller.
    constexpr uint32_t kBattlePosition = 24;
    constexpr uint32_t kPositionReset = 0x00200000u;
    GWrite32(base, settings + kBattlePosition, 1);
    GWrite32(base, kPracticeFlags, GRead32(base, kPracticeFlags) | kPositionReset);
    g_camera = {};
    ResetControllers(base);
}

// Disable the two Practice auto-refills. The position reset has its own refill.
PPC_FUNC(sub_823A9700)
{
    if (!InPractice(base)) __imp__sub_823A9700(ctx, base);
}

PPC_FUNC(sub_823A9778)
{
    if (!InPractice(base)) __imp__sub_823A9778(ctx, base);
}

#include "classic_reaction_hook.inl"
#include "classic_damage_hook.inl"

PPC_FUNC(sub_824D0D58)
{
    if (ctx.lr == 0x8231D1D0u && InPractice(base))
    {
        const uint32_t player = PlayerFighter(base);
        if (player && ctx.r3.u32 == player + kLife - 4)
        {
            ResetControllers(base);
            if (g_camera.ready)
                TekkenForceTraceCamera("position-reset",base,RenderCamera(base),player,g_cameraTick,
                    g_camera.eye.data(),g_camera.target.data());
        }
    }
    __imp__sub_824D0D58(ctx, base);
}

// Solo-versus-Tag can also restore recoverable health independently of Practice.
PPC_FUNC(sub_824D0D78)
{
    const uint32_t fighter = ctx.r3.u32 - (kLife - 4);
    if (InPractice(base) && (fighter == PlayerFighter(base) || IsEnemy(base, fighter))) return;
    __imp__sub_824D0D78(ctx, base);
}

PPC_FUNC(sub_822D4B68)
{
    const uint32_t first = ctx.r3.u32;
    const uint32_t second = ctx.r4.u32;
    // The Force sweep handles both player/enemy and enemy/enemy contact.
    if (EncounterPair(base, first, second) ||
        (InPractice(base) && g_camera.ready && IsEnemy(base, first) && IsEnemy(base, second))) return;
    __imp__sub_822D4B68(ctx, base);
}

PPC_FUNC(sub_822D4E10)
{
    __imp__sub_822D4E10(ctx, base);
    if (InPractice(base) && g_camera.ready)
    {
        RefreshBodyCores(ctx, base);
        ResolveNativeBodyMotion(ctx, base);
        SeparateBodyCores(ctx, base);
    }
}

// Both guest collision paths queue hit reactions and damage for this pair.
PPC_FUNC(sub_822E36C0)
{
    if (!RejectHit(base, ctx.r3.u32, ctx.r4.u32)) __imp__sub_822E36C0(ctx, base);
}

PPC_FUNC(sub_822E3E18)
{
    if (!RejectHit(base, ctx.r3.u32, ctx.r4.u32)) __imp__sub_822E3E18(ctx, base);
}

// The standard collision walker visits the point opponent and its partner.
// Walk all combat pairs once in the larger encounter and retain native effects.
PPC_FUNC(sub_822E4350)
{
    if (!g_fullRoster || !InPractice(base))
    {
        __imp__sub_822E4350(ctx, base);
        return;
    }
    const uint32_t player = PlayerFighter(base);
    for (const uint32_t enemy : Enemies(base))
    {
        if (!enemy || RejectHit(base, player, enemy)) continue;
        CallOnFighter(ctx, base, __imp__sub_822E36C0, player, enemy);
        CallOnFighter(ctx, base, __imp__sub_822E3E18, player, enemy);
        // The entering partner's native Co_fumuA00 can still carry
        // active shapes without an enemy command. It caught a rising
        // player 63 ticks after a running kick. Honor the wake latch for
        // both incoming contact paths, including unowned entry motions.
        // The player's own get-up attacks above remain playable.
        if (g_wake.waiting) continue;
        CallOnFighter(ctx, base, __imp__sub_822E36C0, enemy, player);
        CallOnFighter(ctx, base, __imp__sub_822E3E18, enemy, player);
    }
    // This is the sole directed soldier pair. Keep the normal loop veto
    // and use the unmodified guest hurt volumes, including the vertical test.
    if ((g_attackOwner == 0 || g_attackOwner == 3) && !g_stage.Boss() &&
        g_stage.phase == tekken_force::Phase::Fight && g_stage.Active(0) && g_stage.Active(3))
    {
        const auto actors = Enemies(base);
        const auto source = actors[g_attackOwner], target = actors[3-g_attackOwner];
        const auto& ai = g_enemies[g_attackOwner];
        if (source && target && source != target && ai.committed && !ai.swing.followThrough &&
            !RejectHit(base,player,source) && !RejectHit(base,player,target) &&
            GRead8(base,target+kPosture) < kFirstDownedPosture &&
            ai.swing.Matches(GRead32(base,source+280),ai.generation,GRead32(base,source+kLife),
                             GRead8(base,source+kPosture)))
        {
            const auto frame = GRead32(base,source+212);
            const auto axis = ai.approachAxis;
            const float dx = ReadFloat(base,target)-ReadFloat(base,source);
            const float dz = ReadFloat(base,target+8)-ReadFloat(base,source+8);
            const auto crosses = [&](float x, float z) {
                return tekken_force::classic::CrossingPartner(x*axis.x+z*axis.z,
                    x*axis.z-z*axis.x,ai.swing.action);
            };
            // When a soldier moves past the other, the native hurt
            // volumes can still overlap one tick after the roots clear.
            // Widen the query only. The guest resolves actual contact.
            const auto* a = FighterBody(source);
            const auto* b = FighterBody(target);
            const bool prior = a && b && a->visibleTick == b->visibleTick &&
                g_cameraTick-a->visibleTick <= 1 && a->visibleLife == ai.swing.life &&
                b->visibleLife == GRead32(base,target+kLife) &&
                crosses(b->lastVisible.x-a->lastVisible.x,b->lastVisible.z-a->lastVisible.z);
            if (frame >= GRead32(base,ai.swing.move+100) && frame <= ai.swing.activeEnd &&
                (crosses(dx,dz) || prior))
            {
                CallOnFighter(ctx, base, __imp__sub_822E36C0, source, target);
                CallOnFighter(ctx, base, __imp__sub_822E3E18, source, target);
            }
        }
    }
    g_runningNativePairs = true;
    __imp__sub_822E4350(ctx, base);
    g_runningNativePairs = false;
}

// These phases have four-slot loops even though the extra Practice actor has
// its own pose and moveset. Run the same per-fighter routines for that actor.
PPC_FUNC(sub_822FA6C8)
{
    __imp__sub_822FA6C8(ctx, base);
    if (ExtraActive(base)) CallOnFighter(ctx, base, __imp__sub_822F8C18, kPracticeExtra);
}

PPC_FUNC(sub_822F7F48)
{
    __imp__sub_822F7F48(ctx, base);
    if (!ExtraActive(base)) return;
    // Store the starting point of each swept attack volume before the move advances.
    const uint32_t actor = kPracticeExtra;
    const uint32_t move = GRead32(base, actor + 280);
    const uint32_t skeleton = CallOnFighter(ctx, base, __imp__sub_82397F60, actor);
    const auto count = std::min<unsigned>(GRead8(base, actor + 890), 4);
    for (unsigned i = 0; i < count; ++i)
    {
        if (GRead8(base, move + 97 + i * 2)) continue;
        const uint32_t joint = GRead8(base, move + 96 + i * 2);
        PPCContext sample = ctx;
        sample.r1.u32 -= 128;
        const uint32_t position = sample.r1.u32 + 80;
        for (uint32_t offset = 0; offset < 16; offset += 4) GWrite32(base, position + offset, 0);
        sample.r3.u32 = position;
        sample.r4.u32 = joint;
        sample.r5.u32 = actor + 3280;
        sample.r6.u32 = skeleton;
        sample.r7.u32 = actor;
        __imp__sub_822F74C8(sample, base);
        sample.r3.u32 = actor;
        sample.r4.u32 = joint;
        sample.r5.u32 = position;
        __imp__sub_822FA720(sample, base);
        for (uint32_t offset = 0; offset < 12; offset += 4)
            GWrite32(base, actor + 2080 + i * 24 + offset, GRead32(base, position + offset));
    }
    CallOnFighter(ctx, base, __imp__sub_822FBF98, actor);
}

PPC_FUNC(sub_822FB748)
{
    __imp__sub_822FB748(ctx, base);
    if (!ExtraActive(base)) return;
    CallOnFighter(ctx, base, __imp__sub_822FAF50, kPracticeExtra);
    CallOnFighter(ctx, base, __imp__sub_822FB4F8, kPracticeExtra);
}

PPC_FUNC(sub_822E1ED0)
{
    __imp__sub_822E1ED0(ctx, base);
    if (!ExtraActive(base)) return;
    const uint32_t actor = kPracticeExtra;
    GWrite32(base, actor + 1148, GRead32(base, actor + 1148) & 0x1FE7FFFFu);
    // TU3 has two 64-byte hit records. Clear the queued-hit state each tick.
    for (const uint32_t hit : {actor + 2652, actor + 2716})
    {
        GWrite32(base, hit, actor);
        for (uint32_t offset = 40; offset < 60; offset += 4) GWrite32(base, hit + offset, 0);
        GWrite32(base, hit + 60, GRead32(base, hit + 60) & 0x60005FFFu);
    }
}

PPC_FUNC(sub_822E2060)
{
    __imp__sub_822E2060(ctx, base);
    if (ExtraActive(base)) CallOnFighter(ctx, base, __imp__sub_82317BD0, kPracticeExtra, PlayerFighter(base));
}

// Scope the opponent to the native animation/pose calls. The extra fighter
// cannot replace a permanent roster link. All native consumers must see the
// same living generation, including the phase that supplies look direction.
static uint32_t PoseOpponent(uint8_t* base)
{
    const auto id = g_commit.active ? g_commit.target : g_focus.selected;
    if (!id.generation || id.slot < 0 || id.slot >= int(kMaxEnemies) ||
        (g_fullRoster && g_enemies[id.slot].generation != id.generation)) return 0;
    const auto fighter = Enemies(base)[id.slot];
    return SolidBody(base,fighter) ? fighter : 0;
}

static void WithPlayerOpponent(PPCContext& ctx, uint8_t* base, PPCFunc* native, bool argument)
{
    const uint32_t player = ctx.r3.u32;
    if (!InPractice(base) || !g_camera.ready || player != PlayerFighter(base))
    {
        native(ctx,base);
        return;
    }
    const auto saved = GRead32(base,player+kOpponent);
    const auto bound = PoseOpponent(base);
    // Native reaction and paired throw processing retain the attacker.
    const bool tracking = bound && !Defeated(base,player) && (CanWalk(base,player) || g_commit.active);
    if (tracking)
    {
        GWrite32(base,player+kOpponent,bound);
        if (argument) ctx.r4.u32 = bound;
    }
    if (g_poseSample.tick != g_cameraTick) g_poseSample = {g_cameraTick};
    if (argument) g_poseSample.animation = ctx.r4.u32;
    else g_poseSample.pose = GRead32(base,player+kOpponent);
    native(ctx,base);
    if (tracking) GWrite32(base,player+kOpponent,saved);
}

PPC_FUNC(sub_82318FC0)
{
    WithPlayerOpponent(ctx,base,__imp__sub_82318FC0,true);
}

PPC_FUNC(sub_82320C88)
{
    WithPlayerOpponent(ctx,base,__imp__sub_82320C88,false);
}

PPC_FUNC(sub_822E2590)
{
    __imp__sub_822E2590(ctx, base);
    if (ExtraActive(base))
    {
        PPCContext advance = ctx;
        advance.r3.u32 = kPracticeExtra;
        advance.r4.u32 = PlayerFighter(base);
        advance.r5.u32 = 0;
        __imp__sub_82318FC0(advance, base);
    }
}

// Phase 1 resamples the animation origin after the arena has swept it.
// Reuse the accepted floor for the model only, then restore the guest
// matrix before the next simulation step. Do not edit any joint or root.
struct ModelFloor
{
    uint32_t pose = 0;
    FloorPoint original{}, published{};
};
using ModelFloors = std::array<ModelFloor, kMaxEnemies + 1>;
static thread_local ModelFloors* g_modelFloors = nullptr;

// Identify the two live animation partners independently of target selection.
// No offset is retained after an interruption, reset or reuse of the slot.
static FloorPoint ThrowDisplayOffset(uint8_t* base, const BodyMotion& body)
{
    const auto& player = g_bodyMotion[0];
    if (g_stage.phase != tekken_force::Phase::Fight || !SolidBody(base,player) ||
        GRead8(base,body.fighter+kPosture) != 12 || GRead8(base,player.fighter+kPosture) != 12 ||
        GRead32(base,player.fighter+84) != kMiguel ||
        player.visibleTick != g_cameraTick || player.visibleLife != GRead32(base,player.fighter+kLife) ||
        std::strcmp(MoveName(base,GRead32(base,player.fighter+280)), "Mt_rpk_n")) return {};
    const auto frame = GRead32(base,player.fighter+212);
    for (unsigned i=0;i<kMaxEnemies;++i)
    {
        const auto& other = g_bodyMotion[i+1];
        if ((&body != &player && &body != &other) || !g_enemies[i].generation || !SolidBody(base,other) ||
            other.visibleTick != g_cameraTick || other.visibleLife != GRead32(base,other.fighter+kLife) ||
            GRead8(base,other.fighter+kPosture) != 12 || GRead32(base,other.fighter+212) != frame ||
            GRead32(base,other.fighter+kOpponent) != player.fighter ||
            std::strcmp(MoveName(base,GRead32(base,other.fighter+280)), "Mt_rpk_y")) continue;
        return tekken_force::MiguelThrowOffset(player.position,other.position,frame,&body == &other);
    }
    return {};
}

static void PublishArenaFloor(const PPCContext& ctx, uint8_t* base, uint32_t fighter)
{
    if (!g_modelFloors) return;
    auto* body = FighterBody(fighter);
    if (!body || body->visibleTick != g_cameraTick ||
        body->visibleLife != GRead32(base,fighter+kLife)) return;

    const auto& player = g_bodyMotion[0];
    // Keep the floor through gaps between shapes in a string. The gap
    // itself never earns a push or a head override. Native walking
    // defenders also resample their stride after the movement sweep.
    const bool attacking = g_commit.active && g_commit.singleButton && player.wasInMove &&
        player.visibleTick == g_cameraTick && player.visibleLife == g_commit.life &&
        SolidBody(base,player) && GRead8(base,player.fighter+kPosture) < kFirstDownedPosture;
    // Both actors can resample a stride after the collision sweep during
    // guard or a buffered continuation. Keep the solved translations for
    // display only, without another push or a change of aim.
    const bool playerWalk = SolidBody(base,player) && CanWalk(base,player.fighter);
    // A KO drops the lock before the striking animation has ended.
    // Keep its swept origin until recovery. Native dashes lack the later
    // linear-walk publication, so also retain their swept origin.
    const bool dash = playerWalk && std::strstr(MoveName(base,GRead32(base,player.fighter+280)), "sDASH");
    const bool standing = player.visibleTick == g_cameraTick && SolidBody(base,player) &&
        player.visibleLife == GRead32(base,player.fighter+kLife) &&
        tekken_force::StandingMoveFloor(
            g_stage.phase == tekken_force::Phase::Fight && !g_controls.freeMovement,
            g_commit.active, GRead8(base,player.fighter+kPosture), player.wasInMove, playerWalk, dash);
    const bool recovery = g_stage.phase == tekken_force::Phase::Fight &&
        !g_controls.freeMovement && player.visibleTick == g_cameraTick && SolidBody(base,player) &&
        player.visibleLife == GRead32(base,player.fighter+kLife) &&
        tekken_force::RecoveryFloor(GRead8(base,player.fighter+kPosture),playerWalk,
                                    g_commit.active && !g_commit.singleButton);
    const auto shift = ThrowDisplayOffset(base,*body);
    if (shift.x != 0 || shift.z != 0)
    {
        auto& floor = (*g_modelFloors)[body - g_bodyMotion.data()];
        if (floor.pose) return;
        const auto pose = FighterPose(ctx,base,fighter);
        if (!pose) return;
        const FloorPoint from{ReadFloat(base,pose+48),ReadFloat(base,pose+56)};
        floor = {pose,from,{from.x+shift.x,from.z+shift.z}};
        WriteFloat(base,pose+48,floor.published.x);
        WriteFloat(base,pose+56,floor.published.z);
        return;
    }
    if (body == &player)
    {
        // On return to neutral, keep the swept steps back from a long
        // finisher. The idle matrix can snap to the root a few ticks early.
        const bool idle = playerWalk && !g_commit.active &&
            !NativeWalk(base,fighter) && !NativeLateralMove(base,fighter);
        if (g_stage.phase == tekken_force::Phase::Advance)
        {
            // Arena steering already consumed the sprint displacement.
            // Publishing the run cycle again causes a snap at the gate.
            if (!player.standingFinish && !idle && !(playerWalk && (g_arenaRun ||
                tekken_force::ForwardRun(MoveName(base,GRead32(base,fighter+280)))))) return;
        }
        else if (!player.walkRecovery && !standing && !recovery &&
                 !((idle || (!g_target && playerWalk && NativeLinearWalk(base,fighter))) && !g_controls.freeMovement))
        {
            // A counterhit cancels the commitment next tick. On the hit
            // itself the old lunge can still resample through the attacker.
            // Keep only the fresh post-hit sweep, with no push or aim.
            const bool miguelChord = g_commit.active && !g_commit.singleButton &&
                GRead32(base,fighter+84) == kMiguel;
            const bool interrupted = g_commit.active && (g_commit.singleButton || miguelChord) &&
                player.wasInMove && player.visibleLife < g_commit.life &&
                GRead8(base,fighter+kPosture) == 1;
            // The unpaired reach can resample 580 mm through the defender
            // just before the first spin frame. Keep the swept approach.
            const bool grab = miguelChord && g_commit.life == player.visibleLife &&
                !std::strcmp(MoveName(base,GRead32(base,fighter+280)),"ThrmvLB2_00");
            if (playerWalk || (!attacking && !interrupted && !grab && !MiguelRecovering(base,fighter))) return;
        }
    }
    else if (!CanWalk(base,fighter))
    {
        const auto posture = GRead8(base,fighter+kPosture);
        // Keep a launched fighter on its own swept path. Once the hit
        // lands the attacker may already be out of active shapes.
        bool launch = false;
        const bool following = g_cameraTick - body->launchTick <= 1;
        if ((posture == tekken_force::kLaunchPosture || following) && g_stage.phase == tekken_force::Phase::Fight &&
            SolidBody(base,player) && GRead8(base,player.fighter+kPosture) < kFirstDownedPosture &&
            (!g_commit.active || g_commit.singleButton))
        {
            const auto name = MoveName(base,GRead32(base,fighter+280));
            launch = tekken_force::LaunchFloor(posture,name,following);
            if (launch) body->launchTick = g_cameraTick;
        }
        if (posture >= kFirstDownedPosture && !launch) return;
        // After a hit P1 can be in reaction for the rest of the enemy's
        // lunge. Keep the attacker's own swept floor through that period,
        // but never inherit the turn across an interruption or slot reuse.
        const auto slot = body - g_bodyMotion.data() - 1;
        const auto& enemy = g_enemies[slot];
        const bool enemyStrike = g_attackOwner == slot && enemy.committed &&
            enemy.basis.generation && enemy.basis.generation == enemy.generation &&
            enemy.basis.life == body->visibleLife && enemy.phase == EnemyPhase::Recover &&
            g_stage.phase == tekken_force::Phase::Fight;
        // A continuation after a KO has no target until P1 can walk.
        // Only the living opponent that actually made contact may retain
        // its own swept floor here. Do not assign a lock or a new aim.
        const bool recent = !g_target && enemy.generation && enemy.contactUntil &&
            enemy.contactUntil >= g_cameraTick;
        const bool standingTarget = standing && posture == 1 &&
            (recent || (fighter == g_target && fighter == PoseOpponent(base)));
        // An adjacent guard can resample its stride while the player
        // recovers to neutral, before the first input for a locked walk.
        // Retain both accepted poses for the same recovery interval.
        const bool besideWalk = g_stage.phase == tekken_force::Phase::Fight &&
            player.visibleTick == g_cameraTick && SolidBody(base,player) &&
            player.visibleLife == GRead32(base,player.fighter+kLife) &&
            (player.walkRecovery || (playerWalk && LockedLinearWalk(base,player.fighter)));
        // A guard outside the current lock can still be within reach
        // of a buffered standing attack after the commitment expires.
        if (!attacking && !enemyStrike && !standingTarget && !launch && !recovery &&
            !besideWalk && !(standing && player.standingFinish)) return;
        if (standingTarget && !enemyStrike && LookTraceLevel())
            std::fprintf(stderr,"[tf-standing-target] %llu %u\n",
                (unsigned long long)g_cameraTick, fighter);
    }

    auto& floor = (*g_modelFloors)[body - g_bodyMotion.data()];
    if (floor.pose) return;
    const auto pose = FighterPose(ctx,base,fighter);
    if (!pose) return;
    floor = {pose,{ReadFloat(base,pose+48),ReadFloat(base,pose+56)},body->lastVisible};
    WriteFloat(base,pose+48,floor.published.x);
    WriteFloat(base,pose+56,floor.published.z);
}

// Phase 2 of sub_824C2E88 performs a separate native look calculation.
// It reads fighter+152 again after the animation and pose bindings ended.
PPC_FUNC(sub_822F5E50)
{
    const uint32_t player = ctx.r3.u32;
    // The roster link still points at a retired opponent during GO.
    // Leave the authored head pose intact. The native look routine
    // dereferences its opponent, so a null temporary binding is unsafe.
    const bool active = InPractice(base) && g_camera.ready && SolidBody(base,player);
    if (active && g_fullRoster && player == PlayerFighter(base) &&
        (g_stage.phase == tekken_force::Phase::Advance || g_stage.phase == tekken_force::Phase::Clear))
    {
        if (g_stage.phase == tekken_force::Phase::Advance) PublishArenaFloor(ctx,base,player);
        return;
    }
    const bool arena = active && !g_stage.Finished();
    if (arena) PublishArenaFloor(ctx,base,player);
    if (!arena || player != PlayerFighter(base))
    {
        __imp__sub_822F5E50(ctx,base);
        return;
    }
    const uint32_t saved = GRead32(base,player+kOpponent);
    const uint32_t bound = PoseOpponent(base);
    const bool walk = CanWalk(base,player);
    const bool strike = CommittedStrike(base,player);
    const bool track = !g_controls.freeMovement && bound && bound == g_target && (walk || strike);
    if (track) GWrite32(base,player+kOpponent,bound);
    __imp__sub_822F5E50(ctx,base);
    if (track) GWrite32(base,player+kOpponent,saved);
    static const bool trace = std::getenv("TTT2_TF_GAMEPLAY_TRACE") != nullptr;
    if (trace)
        std::fprintf(stderr,"[tf-look] %llu %u %u %u\n",(unsigned long long)g_cameraTick,
            saved,track ? bound : 0,GRead32(base,player+kOpponent));
}

// The visible skin samples the model matrix again in the next battle
// update, after hit resolution. Replay only the previous pose's accepted
// floor for this call. Keep the current root and hit volumes untouched.
static ModelFloors g_drawFloors{};
static uint64_t g_drawTick = ~uint64_t(0);

// Cache a single matched model sample. Only the skin pass consumes
// the pose. Hit resolution and the following animation use native locals.
// The twist and sleeve links on Miguel's rig branch from the clavicle
// and upper arm. They do not inherit the elbow or wrist automatically.
struct GripRig
{
    unsigned palm;
    std::array<unsigned,9> joints;
};
static constexpr GripRig kGripRigs[] = {
    {96,{11,12,13,24,38,39,40,41,48}},
    {81,{ 7, 8, 9,23,32,33,34,35,46}}
};
// Parent and segment for each joint relative to the clavicle.
static constexpr unsigned kGripSegments[] = {0,1,2,0,0,0,1,1,0};
static_assert(std::size(kGripSegments)==kGripRigs[0].joints.size());

struct GripArm
{
    bool active = false;
    std::array<tekken_force::grip::Basis,std::size(kGripSegments)> local{};
    std::array<tekken_force::GripPoint,std::size(kGripSegments)> offset{};
};
struct GripPose
{
    uint32_t first = 0, victim = 0;
    unsigned frame = 0;
    std::array<GripArm,std::size(kGripRigs)> arms{};
};
static GripPose g_gripPose{};

static tekken_force::GripPoint GripRow(uint8_t* base, uint32_t at)
{
    return {ReadFloat(base,at),ReadFloat(base,at+4),ReadFloat(base,at+8)};
}

static void PrepareGripArm(uint8_t* base, unsigned frame, uint32_t first, uint32_t victim,
                           unsigned side, GripArm& pose)
{
    using namespace tekken_force::grip;
    if (!GripWindow(frame,side!=0)) return;
    const auto& rig = kGripRigs[side];
    auto joint = [&](uint32_t root,unsigned j) { return GripRow(base,root+j*144+112); };
    const auto shoulder = joint(first,rig.joints[0]), elbow = joint(first,rig.joints[1]);
    const auto wrist = joint(first,rig.joints[2]), hand = joint(first,rig.palm)-wrist;
    const unsigned nearArm = frame<=2 || side ? 11 : 7;
    const auto guard = joint(victim,nearArm), other = joint(victim,nearArm+1);
    const Torso body{joint(victim,0),joint(victim,4),joint(victim,74)};
    Point bend{},target{};
    if (!Reach(frame,side!=0,shoulder,elbow,wrist,hand,guard,other,bend,target,body)) return;
    const auto seated = SeatPalm(target,hand,body,guard,other);
    if (!Touching(target+seated,body,guard,other)) return;

    // The main three links rotate in place. Rotate the secondary
    // offsets with the corresponding segment to avoid stretching cloth.
    const Point from[] = {Unit(elbow-shoulder),Unit(wrist-elbow),Unit(hand)};
    const Point to[] = {Unit(bend-shoulder),Unit(target-bend),Unit(seated)};
    const auto clavicle = rig.joints[0]-1;
    Basis parents[3]{};
    for (unsigned i=0; i<3; ++i) parents[0][i] = GripRow(base,first+clavicle*144+64+i*16);
    for (unsigned j=0; j<rig.joints.size(); ++j)
    {
        const auto index = rig.joints[j], segment = kGripSegments[j];
        const auto bone = first+index*144;
        if (GRead32(base,bone+136) != first+(clavicle+segment)*144) return;
        auto turn = [&](Point v) { return Turn(v,from[segment],to[segment]); };
        Basis world{};
        for (unsigned i=0; i<3; ++i) world[i] = turn(GripRow(base,bone+64+i*16));
        Point delta{};
        if (j>=3)
        {
            const auto at = joint(first,index);
            delta = segment ? bend-shoulder+turn(at-elbow) : shoulder-joint(first,clavicle)+turn(at-shoulder);
        }
        if (!Relative(world,parents[segment],pose.local[j],delta,j>=3 ? &pose.offset[j] : nullptr)) return;
        if (j<2) parents[j+1] = world;
    }
    pose.active = true;
}

static void PrepareGripPose(uint8_t* base, unsigned frame, uint32_t first, uint32_t victim, unsigned slot)
{
    if (!first || !victim) return;
    for (unsigned side=0; side<g_gripPose.arms.size(); ++side)
    {
        auto& arm = g_gripPose.arms[side];
        PrepareGripArm(base,frame,first,victim,side,arm);
        if (!arm.active) continue;
        g_gripPose.first = first;
        g_gripPose.victim = slot;
        g_gripPose.frame = frame;
    }
}

static void SwapGripPose(uint8_t* base, GripPose& pose)
{
    for (unsigned side=0; side<pose.arms.size(); ++side)
    {
        auto& arm = pose.arms[side];
        if (!arm.active) continue;
        const auto& rig = kGripRigs[side];
        for (unsigned j=0; j<rig.joints.size(); ++j)
            for (unsigned i=0; i<(j<3 ? 3u : 4u); ++i)
            {
                const auto at = pose.first+rig.joints[j]*144+i*16;
                const auto old = GripRow(base,at);
                auto& row = i<3 ? arm.local[j][i] : arm.offset[j];
                WriteFloat(base,at,row.x);
                WriteFloat(base,at+4,row.y);
                WriteFloat(base,at+8,row.z);
                row = old;
            }
    }
}

struct SoldierSkin
{
    uint32_t first = 0;
    static constexpr unsigned roots[] = {11,7,14,17};
    std::array<tekken_force::classic::armor::Limb,4> limbs{};
    unsigned fitted = 0;
    void Swap(uint8_t* base)
    {
        if (!first) return;
        for (unsigned side=0; side<fitted; ++side)
            for (unsigned j=0; j<3; ++j)
                for (unsigned row=0; row<3; ++row)
                    for (unsigned col=0; col<3; ++col)
                    {
                        auto& value = limbs[side][j][row][col];
                        const auto at = first+(roots[side]+j)*144+row*16+col*4;
                        const float saved = ReadFloat(base,at);
                        WriteFloat(base,at,value);
                        value = saved;
                    }
    }
};

static void PrepareSoldierSkin(PPCContext& ctx, uint8_t* base, SoldierSkin& skin,
                               unsigned slot, uint32_t other)
{
    if (!g_stage.Active(slot)) return;
    const auto fighter = g_bodyMotion[slot+1].fighter;
    if (!LoadedCombot(base,fighter) || fighter != Enemies(base)[slot] ||
        !SolidBody(base,fighter)) return;
    const auto skeleton = CallOnFighter(ctx,base,__imp__sub_82397F60,fighter);
    if (!skeleton || !GRead8(base,skeleton+60)) return;
    const auto info = GRead32(base,skeleton+20), first = GRead32(base,skeleton+32);
    if (!info || !first || first==other) return;
    const auto count = GRead32(base,info+16);
    if (count<14 || count>600) return;
    const unsigned rank = g_stage.actors[slot].rank;
    const auto fit = [&](unsigned side) {
        auto& arm = skin.limbs[side];
        const auto root = SoldierSkin::roots[side];
        const bool leg = side>=2;
        if (root+2 >= count) return false;
        for (unsigned j=0; j<3; ++j)
        {
            const auto at = first+(root+j)*144;
            if ((j || !leg) && GRead32(base,at+136) != at-144) return false;
            for (unsigned row=0; row<4; ++row)
            {
                const auto p = GripRow(base,at+row*16);
                arm[j][row] = {p.x,p.y,p.z};
            }
        }
        return tekken_force::classic::armor::Fit(arm,rank,leg);
    };
    if (!fit(0) || !fit(1)) return;
    // Require both native chains, including the terminal foot links.
    // A model variant with different legs can keep the original fit.
    skin.fitted = count > 21 && GRead32(base,first+20*144+136)==first+16*144 &&
        GRead32(base,first+21*144+136)==first+19*144 && fit(2) && fit(3) ? 4 : 2;
    skin.first = first;
    static bool logged[kMaxEnemies][4]{};
    if (!logged[slot][rank])
    {
        logged[slot][rank] = true;
        std::fprintf(stderr,"[tf-armor] slot=%u rank=%u joints=%u limbs=%u\n",
                     slot,rank,count,skin.fitted);
    }
}

PPC_FUNC(sub_82446C38)
{
    ModelFloors restore{};
    if (InPractice(base) && g_camera.ready && g_drawTick != ~uint64_t(0) && g_cameraTick == g_drawTick+1)
    {
        for (unsigned i=0; i<g_drawFloors.size(); ++i)
        {
            const auto& f = g_drawFloors[i];
            const auto& body = g_bodyMotion[i];
            if (!f.pose || (i && f.original.x == f.published.x && f.original.z == f.published.z) ||
                body.visibleTick != g_drawTick || !SolidBody(base,body) ||
                body.visibleLife != GRead32(base,body.fighter+kLife) ||
                FighterPose(ctx,base,body.fighter) != f.pose) continue;
            restore[i] = {f.pose,{ReadFloat(base,f.pose+48),ReadFloat(base,f.pose+56)},f.published};
            WriteFloat(base,f.pose+48,f.published.x);
            WriteFloat(base,f.pose+56,f.published.z);
            if (LookTraceLevel() == 2)
                std::fprintf(stderr,"[tf-draw] %llu %u %.2f %.2f %.2f %.2f\n",(unsigned long long)g_drawTick,
                    i,restore[i].original.x,restore[i].original.z,f.published.x,f.published.z);
        }
    }
    auto pose = g_gripPose;
    bool apply = false;
    const auto player = g_bodyMotion[0].fighter;
    if (pose.first && restore[0].pose && restore[pose.victim].pose)
    {
        const auto skeleton = CallOnFighter(ctx,base,__imp__sub_82397F60,player);
        apply = skeleton && GRead8(base,skeleton+60) && GRead32(base,skeleton+32) == pose.first;
    }
    if (apply) SwapGripPose(base,pose);
    SoldierSkin skins[2]{};
    if (g_fullRoster && g_camera.ready && InPractice(base) && !g_stage.Boss() &&
        g_stage.phase == tekken_force::Phase::Fight)
    {
        PrepareSoldierSkin(ctx,base,skins[0],0,0);
        PrepareSoldierSkin(ctx,base,skins[1],3,skins[0].first);
        for (auto& skin : skins) skin.Swap(base);
    }
    __imp__sub_82446C38(ctx,base);
    for (auto& skin : skins) skin.Swap(base);
    if (apply)
    {
        SwapGripPose(base,pose);
        if (LookTraceLevel() == 2)
            for (unsigned side=0; side<pose.arms.size(); ++side)
            {
                if (!pose.arms[side].active) continue;
                const auto& rig = kGripRigs[side];
                const auto& ids = rig.joints;
                for (unsigned j : {ids[0],ids[1],ids[2],ids[3],ids[5],ids[6],ids[7],rig.palm})
                {
                    const auto bone = pose.first+j*144;
                    const auto p = GripRow(base,bone+112);
                    std::fprintf(stderr,"[tf-grip-draw] %llu %u %u %u %.2f %.2f %.2f\n",
                        (unsigned long long)g_drawTick,player,j,pose.frame,p.x,p.y,p.z);
                }
            }
    }
    for (const auto& f : restore)
    {
        if (!f.pose || ReadFloat(base,f.pose+48) != f.published.x ||
            ReadFloat(base,f.pose+56) != f.published.z) continue;
        WriteFloat(base,f.pose+48,f.original.x);
        WriteFloat(base,f.pose+56,f.original.z);
    }
}

static void TraceSkeleton(const PPCContext& ctx, uint8_t* base, uint32_t player)
{
    const auto level = LookTraceLevel();
    if (!level || !g_camera.ready || !InPractice(base) || !player || player != PlayerFighter(base)) return;
    const auto s=CallOnFighter(ctx,base,__imp__sub_82397F60,player);
    if (!s || !GRead8(base,s+60) || !GRead32(base,s+20)) return;
    const auto count=GRead32(base,GRead32(base,s+20)+16), first=GRead32(base,s+32);
    if (!first || count>600) return;
    if (g_modelFloors && (*g_modelFloors)[0].pose && count >= 22)
    {
        const auto& floor = (*g_modelFloors)[0];
        std::fprintf(stderr,"%s %llu %.2f %.2f %.2f %.2f %.2f %.2f\n",
            g_bodyMotion[0].walkRecovery ? "[tf-walk-recovery]" :
            CanWalk(base,player) && !NativeWalk(base,player) && !NativeLateralMove(base,player) ? "[tf-idle]" :
            g_stage.phase == tekken_force::Phase::Advance ? "[tf-travel]" :
            g_commit.active ? "[tf-model]" : "[tf-stance]", (unsigned long long)g_cameraTick,floor.original.x,floor.original.z,
            floor.published.x,floor.published.z,ReadFloat(base,first+112),ReadFloat(base,first+120));
    }
    for (unsigned i : {0u,2u,4u,5u,74u,106u})
    {
        if (i >= count || (i != 5 && level != 2)) continue;
        uint32_t j=first+i*144;
        int parent=int(GRead32(base,j+136)-first)/144;
        // Emit one whole record so other diagnostic threads cannot split
        // a late joint sample and leave the earlier pose as a false jump.
        char line[1536];
        int n = std::snprintf(line,sizeof(line),"[tf-bone] %llu 1 %u %d",
                              (unsigned long long)g_cameraTick,i,parent);
        for (int c=0;c<32 && n>=0 && n<int(sizeof(line));++c)
            if (c%4<3) n += std::snprintf(line+n,sizeof(line)-n," %.4f",ReadFloat(base,j+4*c));
        std::fprintf(stderr,"%s\n",line);
    }
}
PPC_FUNC(sub_82294410)
{
    const auto fighter=ctx.r3.u32;
    __imp__sub_82294410(ctx,base);
    TraceSkeleton(ctx,base,fighter);
}

// Rebuild one displayed skeleton and keep its skin at the same
// position. Restore the guest matrix with the other floors afterwards.
static void ShiftThrowModel(const PPCContext& ctx, uint8_t* base, ModelFloor& floor,
                            uint32_t fighter, uint32_t pose, float dx, float dz)
{
    if (!floor.pose) floor = {pose,{ReadFloat(base,pose+48),ReadFloat(base,pose+56)},{}};
    floor.published = {ReadFloat(base,pose+48)+dx,ReadFloat(base,pose+56)+dz};
    WriteFloat(base,pose+48,floor.published.x);
    WriteFloat(base,pose+56,floor.published.z);
    // The late FK pass refreshes the primary links but can leave
    // secondary world matrices (notably fingers and head) at the old
    // origin. Follow the same rigid translation exactly once. Never
    // edit local rotations, offsets, or a matrix rebuilt by the guest.
    const auto s = CallOnFighter(ctx,base,__imp__sub_82397F60,fighter);
    const auto info = s && GRead8(base,s+60) ? GRead32(base,s+20) : 0u;
    const auto first = info ? GRead32(base,s+32) : 0u;
    const auto count = first ? GRead32(base,info+16) : 0u;
    std::array<FloorPoint,600> before;
    if (count <= before.size())
        for (unsigned j=22; j<count; ++j)
        {
            const auto joint = first+j*144;
            before[j] = {ReadFloat(base,joint+112),ReadFloat(base,joint+120)};
        }
    CallOnFighter(ctx,base,__imp__sub_82294410,fighter);
    if (count <= before.size() && first && GRead32(base,s+32) == first)
        for (unsigned j=22; j<count; ++j)
        {
            const auto joint = first+j*144;
            const auto parent = GRead32(base,joint+136);
            if (parent < first || parent >= first+count*144 ||
                before[j].x != ReadFloat(base,joint+112) || before[j].z != ReadFloat(base,joint+120)) continue;
            WriteFloat(base,joint+112,before[j].x+dx);
            WriteFloat(base,joint+120,before[j].z+dz);
        }
    if (fighter == PlayerFighter(base)) TraceSkeleton(ctx,base,fighter);
}

// On a running hit the pair loses its shared origin immediately.
// Start from the last displayed positions, including the attacker's
// stomp. Its native follow-through can resample another 4 m of run
// when the downed player changes posture. Keep that entrance on its
// reserved floor until the move ends, even after the pair separates.
static void RecoverBrokenGrip(const PPCContext& ctx, uint8_t* base, ModelFloors& floors)
{
    auto& p = g_bodyMotion[0];
    if (!p.grip.life || p.grip.tick == g_cameraTick) return;
    const bool fresh = p.grip.tick+1 == g_cameraTick && p.visibleTick == g_cameraTick &&
        SolidBody(base,p) && g_stage.phase == tekken_force::Phase::Fight;
    const bool hit = fresh && !p.grip.returning && p.visibleLife < p.grip.life &&
        GRead8(base,p.fighter+kPosture) == tekken_force::kLaunchPosture;
    if (!hit && !(fresh && p.grip.returning && p.visibleLife == p.grip.life && !CanWalk(base,p.fighter)))
    {
        p.grip = {};
        return;
    }
    bool pending = false;
    for (unsigned i = 0; i < g_bodyMotion.size(); ++i)
    {
        auto& body = g_bodyMotion[i];
        auto& prior = body.grip;
        if (!prior.life || prior.tick+1 != g_cameraTick || body.visibleTick != g_cameraTick ||
            !SolidBody(base,body) || (i && prior.life != body.visibleLife)) continue;
        const auto fighter = body.fighter;
        const auto name = MoveName(base,GRead32(base,fighter+280));
        const bool entry = i && g_enemies[i-1].entering && !std::strcmp(name,"Co_fumu_01");
        if (i && !entry && std::strcmp(name,"Mt_rpk_y")) continue;
        const auto pose = FighterPose(ctx,base,fighter);
        if (!pose) continue;
        const FloorPoint raw{ReadFloat(base,pose+48),ReadFloat(base,pose+56)};
        const auto goal = entry ? body.lastVisible : raw;
        const auto next = tekken_force::RecoverPose(prior.at,goal,[](FloorPoint to) { return to; });
        const bool catching = std::hypot(next.x-goal.x,next.z-goal.z) > .01f;
        if (next.x != raw.x || next.z != raw.z)
            ShiftThrowModel(ctx,base,floors[i],fighter,pose,next.x-raw.x,next.z-raw.z);
        if (LookTraceLevel() == 2)
            std::fprintf(stderr,"[tf-grip-break] %llu %u %s %.2f %.2f %.2f %.2f %.2f %.2f\n",
                (unsigned long long)g_cameraTick,i,name,prior.at.x,prior.at.z,raw.x,raw.z,next.x,next.z);
        pending |= entry || catching;
        if (!i || entry || catching) prior = {g_cameraTick,next,body.visibleLife,true};
        else prior = {};
    }
    if (!pending) p.grip = {};
}

// The native push spheres are one pose behind the spin. A running
// bystander can even disable its pelvis sphere. Use the final pelvis
// and upper joint from the same model pass for all three fighters.
static void ClearThrowBystanders(const PPCContext& ctx, uint8_t* base, ModelFloors& floors)
{
    const auto& player = g_bodyMotion[0];
    // Miguel's common offset reaches zero on frame 65. The held
    // actor still has a published matrix during the following release.
    if (!InPractice(base) || !g_camera.ready || !SolidBody(base,player) ||
        GRead32(base,player.fighter+84) != kMiguel || GRead8(base,player.fighter+kPosture) != 12)
        return;
    unsigned victim = 0;
    for (unsigned i = 1; i < floors.size(); ++i)
    {
        if (!floors[i].pose) continue;
        const auto shift = ThrowDisplayOffset(base,g_bodyMotion[i]);
        if (shift.x || shift.z) { victim = i; break; }
    }
    // The spin offset ends at landing, but Miguel can still cross a
    // guard as his arms swing back into stance.
    const auto frame = GRead32(base,player.fighter+212);
    if (!victim && !(frame >= 87 && MiguelRecovering(base,player.fighter))) return;
    struct Sample
    {
        FloorPoint at{};
        tekken_force::BodyCore core{};
        tekken_force::GripShape shape{};
        uint32_t first = 0;
        bool limbs = false;
        uint32_t pose = 0;
    };
    std::array<Sample,kMaxEnemies+1> samples{};
    for (unsigned i = 0; i < samples.size(); ++i)
    {
        const auto& body = g_bodyMotion[i];
        if (body.visibleTick != g_cameraTick || !SolidBody(base,body) ||
            body.visibleLife != GRead32(base,body.fighter+kLife)) continue;
        const auto s = CallOnFighter(ctx,base,__imp__sub_82397F60,body.fighter);
        if (!s || !GRead8(base,s+60)) continue;
        const auto info = GRead32(base,s+20), hip = GRead32(base,s+32);
        if (!info || !hip || GRead32(base,info+16) < 5) continue;
        const auto chest = hip + 4*144;
        const FloorPoint root{ReadFloat(base,hip+112),ReadFloat(base,hip+120)};
        const FloorPoint lean{ReadFloat(base,chest+112)-root.x,ReadFloat(base,chest+120)-root.z};
        const float high = ReadFloat(base,chest+116), low = ReadFloat(base,hip+116);
        if (!std::isfinite(high) || !std::isfinite(low) || !(std::hypot(lean.x,lean.z)<900.f)) continue;
        auto& sample = samples[i];
        sample.pose = FighterPose(ctx,base,body.fighter);
        sample.at = root;
        sample.core[0] = {lean,high,288.f};
        sample.core[1] = {{},low,360.f};
        const auto count = GRead32(base,info+16);
        if (count <= 96 || count > 600) continue;
        tekken_force::GripJoints joints{};
        sample.limbs = true;
        for (unsigned k=0; k<joints.size(); ++k)
        {
            const auto j = hip + tekken_force::kGripJoints[k]*144;
            auto& p = joints[k];
            p = {ReadFloat(base,j+112),ReadFloat(base,j+116),ReadFloat(base,j+120)};
            if (!(std::abs(p.x-root.x)<2200.f && std::abs(p.z-root.z)<2200.f && std::abs(p.y-low)<2200.f))
            {
                sample.limbs = false;
                break;
            }
        }
        sample.first = hip;
        if (sample.limbs) sample.shape = tekken_force::GripVolumes(joints);
    }
    if (!samples[0].pose || !samples[victim].pose) return;
    if (victim && samples[0].limbs && samples[victim].limbs)
    {
        auto& held = samples[victim];
        const auto shift = tekken_force::MiguelGripEase(samples[0].at,held.at,frame);
        if (shift.x || shift.z)
        {
            ShiftThrowModel(ctx,base,floors[victim],g_bodyMotion[victim].fighter,held.pose,shift.x,shift.z);
            held.at.x += shift.x;
            held.at.z += shift.z;
            for (auto& sphere : held.shape)
            {
                sphere.center.x += shift.x;
                sphere.center.z += shift.z;
            }
        }
        PrepareGripPose(base,frame,samples[0].first,held.first,victim);
    }
    for (unsigned i = 1; i < samples.size(); ++i)
    {
        auto& other = samples[i];
        const auto fighter = g_bodyMotion[i].fighter;
        if (!other.pose || i == victim || GRead8(base,fighter+kPosture) >= kFirstDownedPosture) continue;
        const auto original = other.at;
        // The native running attack can interrupt the grab at frame
        // 12. Only bring back its missed continuation, otherwise the
        // waiting actor crosses the spin and teleports back on idle.
        if (g_enemies[i-1].entering && !g_enemies[i-1].committed &&
            !std::strcmp(MoveName(base,GRead32(base,fighter+280)),"Co_fumuA00"))
        {
            const auto frame = GRead32(base,fighter+212);
            other.at = tekken_force::ThrowEntryPose(g_bodyMotion[i].lastVisible,other.at,frame);
            if (LookTraceLevel() == 2)
                std::fprintf(stderr,"[tf-grip-entry] %llu %u %u %.2f %.2f %.2f %.2f\n",
                    (unsigned long long)g_cameraTick,i,frame,original.x,original.z,other.at.x,other.at.z);
        }
        const auto entry = other.at;
        for (unsigned partner : {victim,0u})
        {
            if (!victim) break; // Ordinary body sweeps resume after landing.
            const auto& pivot = samples[partner];
            const auto clip = [&](FloorPoint to) {
                tekken_force::ClampArenaDepth(to.x,to.z,g_camera.centerX,g_camera.centerZ,
                                              g_camera.rightX,g_camera.rightZ);
                float f = 1.f;
                for (unsigned j = 0; j < samples.size(); ++j)
                    if (j != i && j != partner && samples[j].pose)
                        f = std::min(f,tekken_force::BodyTravelFraction(other.at,to,other.core,
                                                                       samples[j].at,samples[j].core));
                return FloorPoint{std::lerp(other.at.x,to.x,f),std::lerp(other.at.z,to.z,f)};
            };
            other.at = tekken_force::ClearEnemyPose(pivot.at,pivot.core,other.at,other.core,clip,
                                                   tekken_force::kBodyContactDistance);
        }
        // Let an active hit interrupt the grab. A waiting guard yields
        // sideways to the first swing and the opposite way on recovery.
        const auto& pivot = samples[0];
        const float x = entry.x-pivot.at.x, z = entry.z-pivot.at.z;
        const float length = std::hypot(x,z);
        if (frame >= 25 && length > 1.f && length < 3200.f && other.limbs && pivot.limbs &&
            !g_enemies[i-1].committed && (CanWalk(base,fighter) ||
            (g_enemies[i-1].entering && GRead32(base,fighter+212)>12 &&
             !std::strcmp(MoveName(base,GRead32(base,fighter+280)),"Co_fumuA00"))))
        {
            const float side = frame <= 65 ? -.5f : .68f;
            const float scale = 1.f/(length*std::sqrt(1.f+side*side));
            const FloorPoint away{(x-side*z)*scale,(z+side*x)*scale};
            const FloorPoint shift{other.at.x-original.x,other.at.z-original.z};
            float need = tekken_force::GripClearance(pivot.shape,other.shape,shift,away,false);
            if (victim && samples[victim].limbs)
                need = std::max(need,tekken_force::GripClearance(samples[victim].shape,other.shape,
                                                               shift,away,frame <= 37));
            auto& prior = g_bodyMotion[i].yield;
            const float previous = prior.life == g_bodyMotion[i].visibleLife && prior.tick+1 == g_cameraTick
                ? std::hypot(prior.shift.x,prior.shift.z) : 0.f;
            const float distance = tekken_force::GuardYield(need,previous);
            FloorPoint to{other.at.x+away.x*distance,other.at.z+away.z*distance};
            tekken_force::ClampArenaDepth(to.x,to.z,g_camera.centerX,g_camera.centerZ,
                                         g_camera.rightX,g_camera.rightZ);
            float travel = 1.f;
            for (unsigned j=0; j<samples.size(); ++j)
                if (j != i && samples[j].pose)
                    travel = std::min(travel,tekken_force::BodyTravelFraction(other.at,to,other.core,
                                                                            samples[j].at,samples[j].core));
            const FloorPoint extra{(to.x-other.at.x)*travel,(to.z-other.at.z)*travel};
            other.at.x += extra.x;
            other.at.z += extra.z;
            prior = {g_cameraTick,extra,g_bodyMotion[i].visibleLife};
        }
        const float dx = other.at.x-original.x, dz = other.at.z-original.z;
        if (!dx && !dz) continue;
        // Update the displayed skeleton and skin together. Keep roots,
        // hit timing and damage in the original simulation.
        ShiftThrowModel(ctx,base,floors[i],fighter,other.pose,dx,dz);
        if (LookTraceLevel() == 2)
            std::fprintf(stderr,"[tf-grip-shift] %llu %u %.2f %.2f\n",
                (unsigned long long)g_cameraTick,i,dx,dz);
    }
    if (GRead32(base,player.fighter+212) <= 65)
        for (unsigned i = 0; i < samples.size(); ++i)
        {
            auto& actor = g_bodyMotion[i];
            if (samples[i].pose && (!i || i == victim || g_enemies[i-1].entering))
                actor.grip = {g_cameraTick,samples[i].at,actor.visibleLife,false};
        }
}

PPC_FUNC(sub_822CD798)
{
    // Native animation/root processing also runs between battle ticks.
    // Resolve any resulting displacement before publishing the model.
    if (InPractice(base) && g_camera.ready)
    {
        ResolveNativeBodyMotion(ctx, base);
        ResolveModelBodyMotion(ctx, base);
    }
    ModelFloors floors{};
    auto* outer = g_modelFloors;
    g_modelFloors = &floors;
    __imp__sub_822CD798(ctx, base);
    if (ExtraActive(base))
    {
        const uint32_t models = GRead32(base, kFighterModels);
        // Sample the fifth skeleton in both native model-update phases.
        for (const uint32_t phase : {1u, 2u})
        {
            PPCContext sample = ctx;
            sample.r3.u32 = models;
            sample.r4.u32 = 4;
            sample.r5.u32 = phase;
            __imp__sub_82445A50(sample, base);
        }
        CallOnFighter(ctx, base, __imp__sub_82294410, kPracticeExtra);
    }
    g_gripPose = {};
    ClearThrowBystanders(ctx,base,floors);
    if (g_camera.ready && InPractice(base))
    {
        RecoverBrokenGrip(ctx,base,floors);
        // A guard can still be a short step off its root as the pair
        // separates. Ease back only while that same fighter is walking.
        for (unsigned i=1; i<floors.size(); ++i)
        {
            auto& body = g_bodyMotion[i];
            auto& prior = body.yield;
            if (!prior.life || prior.tick+1 != g_cameraTick || body.visibleTick != g_cameraTick ||
                body.visibleLife != prior.life || !SolidBody(base,body) || !CanWalk(base,body.fighter) ||
                g_stage.phase != tekken_force::Phase::Fight || g_enemies[i-1].committed) continue;
            const float remaining = std::hypot(prior.shift.x,prior.shift.z);
            if (remaining <= 48.f) continue;
            const auto pose = FighterPose(ctx,base,body.fighter);
            if (!pose) continue;
            const float weight = 1.f-48.f/remaining;
            const FloorPoint from{ReadFloat(base,pose+48),ReadFloat(base,pose+56)};
            FloorPoint to{from.x+prior.shift.x*weight,from.z+prior.shift.z*weight};
            tekken_force::ClampArenaDepth(to.x,to.z,g_camera.centerX,g_camera.centerZ,
                                         g_camera.rightX,g_camera.rightZ);
            float fraction = 1.f;
            for (const auto& other : g_bodyMotion)
                if (&other != &body && SolidBody(base,other) && other.visibleTick == g_cameraTick)
                    fraction = std::min(fraction,tekken_force::BodyTravelFraction(
                        from,to,body.core,other.lastVisible,other.core));
            prior = {g_cameraTick,{(to.x-from.x)*fraction,(to.z-from.z)*fraction},body.visibleLife};
            ShiftThrowModel(ctx,base,floors[i],body.fighter,pose,prior.shift.x,prior.shift.z);
        }
    }
    g_modelFloors = outer;
    g_drawFloors = floors;
    g_drawTick = g_cameraTick;
    for (const auto& floor : floors)
    {
        if (!floor.pose || ReadFloat(base,floor.pose+48) != floor.published.x ||
            ReadFloat(base,floor.pose+56) != floor.published.z) continue;
        WriteFloat(base,floor.pose+48,floor.original.x);
        WriteFloat(base,floor.pose+56,floor.original.z);
    }
    if (LookTraceLevel() && g_camera.ready && InPractice(base))
    {
        for (const auto& body : g_bodyMotion)
        {
            if (!SolidBody(base,body) || body.visibleTick != g_cameraTick) continue;
            const auto skeleton = CallOnFighter(ctx,base,__imp__sub_82397F60,body.fighter);
            if (!skeleton || !GRead8(base,skeleton+60)) continue;
            const auto info = GRead32(base,skeleton+20), first = GRead32(base,skeleton+32);
            if (!info || !first || GRead32(base,info+16) < 22) continue;
            if (&body != &g_bodyMotion[0] && (GRead8(base,body.fighter+kPosture) >= kFirstDownedPosture ||
                g_cameraTick - body.launchTick <= 1))
            {
                const auto& floor = floors[&body - g_bodyMotion.data()];
                std::fprintf(stderr,"[tf-air] %llu %u %u %s %u %d %.2f %.2f %.2f\n",
                    (unsigned long long)g_cameraTick,body.fighter,GRead8(base,body.fighter+kPosture),
                    MoveName(base,GRead32(base,body.fighter+280)),GRead32(base,body.fighter+212),
                    int(floor.pose != 0),floor.original.x,floor.original.z,ReadFloat(base,first+116));
            }
            // Keep the final joint publication for each actor and tick. Do not
            // assume that a simulation root is the visible hip during a lunge.
            if (auto* out = ReachTrace())
            {
                if (&body == &g_bodyMotion[0] && TekkenForceFrameDirectory())
                {
                    const auto frame = GRead32(base,body.fighter+212);
                    const bool kick = GRead8(base,body.fighter+kPosture) == 26 &&
                                      frame >= 20 && frame <= 36;
                    TekkenForceTagPose(kick ? g_cameraTick : 0);
                }
                std::fprintf(out,"pose %llu %08X %u %u", (unsigned long long)g_cameraTick,
                    body.fighter,GRead32(base,body.fighter+280),GRead32(base,body.fighter+212));
                for (unsigned j : tekken_force::kGripJoints)
                {
                    if (j >= GRead32(base,info+16)) continue;
                    const auto joint = first+j*144;
                    std::fprintf(out," %u %.3f %.3f %.3f",j,ReadFloat(base,joint+112),
                        ReadFloat(base,joint+116),ReadFloat(base,joint+120));
                }
                std::fputc('\n',out);
            }
            if (LookTraceLevel() == 2 && g_bodyMotion[0].fighter &&
                GRead8(base,g_bodyMotion[0].fighter+kPosture) == 12)
            {
                for (unsigned j : tekken_force::kGripJoints)
                {
                    if (j >= GRead32(base,info+16)) continue;
                    const auto joint = first+j*144;
                    std::fprintf(stderr,"[tf-limb] %llu %u %u %d %.2f %.2f %.2f\n",
                        (unsigned long long)g_cameraTick,body.fighter,j,int(GRead32(base,joint+136)-first)/144,
                        ReadFloat(base,joint+112),ReadFloat(base,joint+116),ReadFloat(base,joint+120));
                    if (j != 0 && j != 4) continue;
                    std::fprintf(stderr,"[tf-grip-core] %llu %u %u %s %.2f %.2f %.2f\n",
                        (unsigned long long)g_cameraTick,body.fighter,j,
                        MoveName(base,GRead32(base,body.fighter+280)),
                        ReadFloat(base,joint+112),ReadFloat(base,joint+116),ReadFloat(base,joint+120));
                }
            }
            // Optional wrist and upper body diagnostics for Miguel X+A.
            if (LookTraceLevel() == 2 && GRead8(base,body.fighter+kPosture) == 12)
            {
                const auto name = MoveName(base,GRead32(base,body.fighter+280));
                if (!std::strcmp(name,"Mt_rpk_n") || !std::strcmp(name,"Mt_rpk_y"))
                {
                    std::fprintf(stderr,"[tf-bind] %llu %u %s %u\n",
                        (unsigned long long)g_cameraTick,body.fighter,name,GRead32(base,body.fighter+212));
                    for (unsigned j : {0u,2u,4u,5u,6u,7u,8u,9u,10u,11u,12u,13u,74u})
                    {
                        if (j >= GRead32(base,info+16)) continue;
                        const auto joint = first+j*144;
                        std::fprintf(stderr,"[tf-arm] %llu %u %u %d %.2f %.2f %.2f\n",
                            (unsigned long long)g_cameraTick,body.fighter,j,int(GRead32(base,joint+136)-first)/144,
                            ReadFloat(base,joint+112),ReadFloat(base,joint+116),ReadFloat(base,joint+120));
                    }
                }
            }
            std::fprintf(stderr,"[tf-floor] %llu %u %.2f %.2f %.2f %.2f\n",
                (unsigned long long)g_cameraTick,body.fighter,body.lastVisible.x,body.lastVisible.z,
                ReadFloat(base,first+112),ReadFloat(base,first+120));
        }
    }
}

PPC_FUNC(sub_822D3580)
{
    __imp__sub_822D3580(ctx, base);
    if (!InPractice(base) || !g_camera.ready) return;
    const uint32_t player = PlayerFighter(base);
    auto* body = FighterBody(player);
    if (!body || !SolidBody(base, *body)) return;

    const uint32_t move = GRead32(base, player + 280);
    const bool walk = LinearWalkName(MoveName(base, move));
    const bool finishingWalk = body->walkMove && CanWalk(base, player);
    if (!walk && !finishingWalk)
    {
        body->walkMove = 0;
        return;
    }
    if (body->walkTick != g_cameraTick)
    {
        // This phase advances the displayed pose again after the model hook.
        // The difference between successive native offsets is one walk step.
        // A loop reset is a new origin and must never travel the whole cycle.
        const uint32_t frame = GRead32(base, player + 212);
        const FloorPoint root = FloorPosition(base, player);
        const FloorPoint offset{ReadFloat(base, player + 20) - root.x,
                                ReadFloat(base, player + 28) - root.z};
        if (walk && LockedLinearWalk(base, player))
        {
            const bool sameCycle = move == body->walkMove && frame >= body->walkFrame;
            const FloorPoint previous = sameCycle ? body->walkOffset : FloorPoint{};
            const FloorPoint delta{offset.x - previous.x,offset.z - previous.z};
            const bool next = sameCycle && frame == body->walkFrame + 1 &&
                              body->walkTick + 1 == g_cameraTick;
            if (!sameCycle) body->walkStart = !body->walkMove;
            const FloorPoint right{g_camera.rightX,g_camera.rightZ};
            const float length = std::hypot(delta.x,delta.z);
            const float forward = delta.x*right.x + delta.z*right.z;
            if (tekken_force::classic::WalkDelta(length,forward,body->walkIntent,next))
            {
                const auto start = body->position;
                // Consume unused walk offsets, including a change of clip
                // on the release tick. Only the delta uses sameCycle.
                const bool stopping = g_stage.phase == tekken_force::Phase::Fight &&
                    tekken_force::StopWalkStride(body->walkMove != 0,body->walkIntent,
                                                body->visibleLife == GRead32(base,player+kLife));
                auto step = stopping ? FloorPoint{} : delta;
                // Expanded holds the entry stride on the stage axis (21/24).
                // The looping walk (22/26) then follows the opponent. Only
                // straighten distant approaches, leaving close tracking intact.
                if (!stopping && body->walkStart && forward * body->walkIntent > 0 &&
                    g_stage.phase == tekken_force::Phase::Fight && SolidBody(base,g_target) &&
                    std::abs((ReadFloat(base,g_target)-start.x)*right.x +
                             (ReadFloat(base,g_target+8)-start.z)*right.z) > 2400)
                {
                    const float stride = std::copysign(length, forward);
                    step = {stride*right.x,stride*right.z};
                }
                if (!stopping && body->attackExitTick == g_cameraTick && g_stage.phase == tekken_force::Phase::Fight &&
                    g_rbEvent == tekken_force::TargetAction::None && SolidBody(base,g_target) &&
                    body->visibleLife == GRead32(base,player+kLife))
                {
                    const float along = (ReadFloat(base,g_target)-start.x)*right.x +
                                        (ReadFloat(base,g_target+8)-start.z)*right.z;
                    step = tekken_force::AttackExitStride(delta,right,body->walkIntent,along);
                    if (LookTraceLevel() == 2)
                        std::fprintf(stderr,"[tf-exit-stride] %llu %d %.3f %.3f %.3f\n",
                            (unsigned long long)g_cameraTick,body->walkIntent,along,
                            delta.x*right.x+delta.z*right.z,step.x*right.x+step.z*right.z);
                }
                // Only a locked walk against an upright soldier shares
                // the neutral spacing band. Attacks, sidesteps and free
                // movement still use the full native contact sweep.
                if (!stopping && g_fullRoster && !g_stage.Boss() && !g_commit.active &&
                    g_stage.phase == tekken_force::Phase::Fight && SolidBody(base,g_target) &&
                    CanWalk(base,g_target) && !(TekkenForceReadButtons() & kAttackButtons))
                {
                    const auto target = FloorPosition(base,g_target);
                    const float dx = target.x-start.x, dz = target.z-start.z;
                    const float range = std::hypot(dx,dz);
                    const float closing = (dx*step.x+dz*step.z)/std::max(1.f,range);
                    const float fraction = tekken_force::classic::WalkFraction(range,closing);
                    step.x *= fraction;
                    step.z *= fraction;
                }
                // Record the raw offset below even when the stride is
                // rejected, so it cannot reappear on the following frame.
                body->position = ClipBodyTravel(base,*body,start,{start.x+step.x,start.z+step.z});
            }
        }
        body->walkMove = walk ? move : 0;
        body->walkFrame = frame;
        body->walkOffset = offset;
        body->walkTick = g_cameraTick;
    }
    SetFloorPosition(ctx, base, player, body->position.x, body->position.z);
    // Do not undo the model sweep or advance a second time on the same
    // tick. Keep the new stride for the next tick and restore the root.
    const bool exitPose = tekken_force::KeepExitPose(body->wasInMove,
        g_drawTick == g_cameraTick && g_drawFloors[0].pose && g_stage.phase == tekken_force::Phase::Fight &&
        !g_controls.freeMovement && !g_controls.depthMotion,body->lastVisible,body->position);
    if ((body->walkRecovery || exitPose) && body->visibleTick == g_cameraTick &&
        body->visibleLife == GRead32(base,player+kLife))
    {
        const auto pose = FighterPose(ctx,base,player);
        const auto to = FloorPosition(base,player);
        SetPoseFloorPosition(base,player,pose,body->lastVisible.x,body->lastVisible.z);
        CallOnFighter(ctx,base,sub_82294410,player);
        SetPoseFloorPosition(base,player,pose,to.x,to.z);
        if (LookTraceLevel())
            std::fprintf(stderr,"[tf-walk-final] %llu %.2f %.2f %.2f %.2f\n",
                (unsigned long long)g_cameraTick,to.x,to.z,body->lastVisible.x,body->lastVisible.z);
        return;
    }
    // The last walk sample happens after other models are published.
    // A striding or rising torso can be nearer than its gameplay root.
    // Sweep just the extra visual step, then restore the accepted walk.
    if (body->visibleTick == g_cameraTick && LockedLinearWalk(base,player) &&
        body->visibleLife == GRead32(base,player+kLife))
    {
        const auto from = body->lastVisible;
        const auto to = FloorPosition(base,player);
        float travel = 1.0f;
        for (const auto& other : g_bodyMotion)
            if (&other != body && other.visibleTick == g_cameraTick && SolidBody(base,other) &&
                other.visibleLife == GRead32(base,other.fighter+kLife) &&
                (other.launchTick == g_cameraTick || g_drawFloors[&other-g_bodyMotion.data()].pose))
                travel = std::min(travel,tekken_force::BodyTravelFraction(
                    from,to,body->core,other.lastVisible,other.core));
        // A full stride can also finish ahead of the early sweep.
        // Keep the actual displayed endpoint for the next contact.
        const float x = std::lerp(from.x,to.x,travel), z = std::lerp(from.z,to.z,travel);
        body->displayedWalkTick = g_cameraTick;
        body->displayedWalk = {x,z};
        if (travel < 1.0f)
        {
            const auto pose = FighterPose(ctx,base,player);
            if (body->stoppedWalk) body->lastVisible = {x,z};
            g_drawFloors[0] = {pose,to,{x,z}};
            SetPoseFloorPosition(base,player,pose,x,z);
            CallOnFighter(ctx,base,sub_82294410,player);
            SetPoseFloorPosition(base,player,pose,to.x,to.z);
            if (LookTraceLevel())
                std::fprintf(stderr,"[tf-rise-step] %llu %.2f %.2f %.2f %.2f\n",
                    (unsigned long long)g_cameraTick,to.x,to.z,x,z);
            return;
        }
    }
    // A finishing stride can replace an idle pose saved earlier this
    // tick. Give the skin the final stride, just like the joint sample.
    if (g_drawTick == g_cameraTick && (g_drawFloors[0].pose || LockedLinearWalk(base,player)))
    {
        const auto at = FloorPosition(base,player);
        g_drawFloors[0] = {FighterPose(ctx,base,player),at,at};
    }
    CallOnFighter(ctx, base, sub_82294410, player);
}

PPC_FUNC(sub_82323CF8)
{
    __imp__sub_82323CF8(ctx, base);
    if (ExtraActive(base)) CallOnFighter(ctx, base, __imp__sub_82320C88, kPracticeExtra);
}

PPC_FUNC(sub_82320C30)
{
    __imp__sub_82320C30(ctx, base);
    if (!ExtraActive(base)) return;
    GWrite16(base, kPracticeExtra + 192, GRead16(base, kPracticeExtra + 190));
    PPCContext transform = ctx;
    transform.r3.u32 = kPracticeExtra;
    transform.r4.u32 = PlayerFighter(base);
    transform.r5.u32 = 0;
    __imp__sub_822CBD80(transform, base);
}

PPC_FUNC(sub_822E80D0)
{
    if (ExtraActive(base))
    {
        const uint32_t actor = kPracticeExtra;
        GWrite32(base, actor + 1148, GRead32(base, actor + 1148) & ~0x80u);
        for (const uint32_t offset : {1216u, 1220u, 1224u}) GWrite32(base, actor + offset, 0);
        const uint32_t result = CallOnFighter(ctx, base, __imp__sub_822E75F0, actor);
        CallOnFighter(ctx, base, __imp__sub_824D0970, actor + kLife - 4);
        PPCContext event = ctx;
        event.r3.u32 = actor;
        event.r4.u32 = PlayerFighter(base);
        event.r5.u32 = GRead32(base, actor + 2780);
        event.r6.u32 = result;
        __imp__sub_825582D8(event, base);
    }
    __imp__sub_822E80D0(ctx, base);
}

PPC_FUNC(sub_822CC7C8)
{
    __imp__sub_822CC7C8(ctx, base);
    if (!ExtraActive(base)) return;
    CallOnFighter(ctx, base, __imp__sub_82303BB0, kPracticeExtra);
    CallOnFighter(ctx, base, __imp__sub_82396AE0, kPracticeExtra);
    if (!GRead32(base, kPracticeExtra + 2060)) CallOnFighter(ctx, base, __imp__sub_82303840, kPracticeExtra);
}

PPC_FUNC(sub_822E31C8)
{
    __imp__sub_822E31C8(ctx, base);
    if (!ExtraActive(base)) return;
    CallOnFighter(ctx, base, __imp__sub_822E4650, kPracticeExtra);
    CallOnFighter(ctx, base, __imp__sub_82394F48, kPracticeExtra);
    CallOnFighter(ctx, base, __imp__sub_82317EB0, kPracticeExtra);
    CallOnFighter(ctx, base, __imp__sub_822E2B40, kPracticeExtra);
}

float StageAlong(uint8_t* base, uint32_t player)
{
    return (ReadFloat(base, player) - g_camera.centerX) * g_camera.rightX +
           (ReadFloat(base, player + 8) - g_camera.centerZ) * g_camera.rightZ;
}

void UpdateStage(PPCContext& ctx, uint8_t* base, uint32_t player,
                 const std::array<uint32_t, kMaxEnemies>& enemies)
{
    const float along = StageAlong(base, player);
    const auto previous = g_stage.phase;
    unsigned spawn = 0;
    if (g_spawnPartner)
    {
        g_stride = {};
        g_lateralStride = {};
        g_depthTap = {};
        g_classicRecoil = {};
        g_classicFall = {};
        g_run.Enter(g_stage, along);
        if (g_replayGate || g_replayPairCursor >= 0)
        {
            // Isolated comparisons start at the first frame with positive
            // lead HP. Keep the absolute floor coordinates for the bank.
            g_stage = {};
            g_stage.chapter = g_run.chapter;
            g_stage.arena = g_run.arena;
            float gatePlayer = 30557.f;
            if (g_replayPairCursor >= 0)
            {
                g_stage.cursor = g_replayPairCursor;
                g_stage.scroll = float(tekken_force::classic::scripts[g_stage.chapter][g_stage.cursor].x);
                // Four startup frames have elapsed by the time both
                // soldiers are live in the Expanded rank-pair captures.
                gatePlayer = g_stage.scroll - (g_stage.chapter == 2 ? 1906.f : 1904.f);
                g_stage.SetMode(1);
            }
            g_stage.origin = along - gatePlayer;
            g_camera.followX -= gatePlayer * g_camera.rightX;
            g_camera.followZ -= gatePlayer * g_camera.rightZ;
            g_camera.initialAlong -= gatePlayer;
            if (g_replayGate)
            {
                g_stage.scroll = g_run.chapter == 3 ? 30940.f : 30375.f;
                g_stage.SetMode(2);
                g_stage.Spawn(tekken_force::Stage::bossSlot,4096,0,4,0);
            }
            g_stage.Events();
            if (g_replayPairCursor >= 0)
            {
                // Both entries have reached the stage wall before that tick.
                for (unsigned i : {0u, 3u})
                {
                    auto& entry = g_stage.actors[i];
                    float x = entry.along - g_stage.origin;
                    g_stage.Constrain(x, entry.depth, true);
                    entry.along = g_stage.origin + x;
                }
            }
        }
        for (auto& cpu : g_cpu) cpu.Start(EnemyPace());
        g_cpuRandom.Start(g_stage.chapter);
        constexpr uint32_t full = tekken_force::Stage::fullLife;
        constexpr uint32_t life = full;
        GWrite32(base, player + 108, full);
        g_controls.freeMovement = g_stage.phase == tekken_force::Phase::Advance;
        GWrite32(base, player + kLife, life);
        GWrite32(base, player + kLife + 4, life);
        if (std::getenv("TTT2_TF_DIAG"))
            std::fprintf(stderr, "[tf-run] arena=%d player=%u score=%u life=%u/%u\n",
                         g_stage.arena, GRead32(base, player + 84), g_stage.score, life >> 16, full >> 16);
        if (std::getenv("TTT2_TF_DIAG"))
        {
            const auto& pace = EnemyPace();
            std::fprintf(stderr, "[tf-pace] level=%u stageIndex=%u opening=%u partner=%u hold=%u offTarget=%u\n",
                         unsigned(g_run.difficulty),pace.index,pace.delay[0],pace.partnerDelay,
                         pace.partnerHold,pace.offTarget);
        }
        spawn = g_stage.active;
        GWrite32(base, enemies[0] + kSolo, 0);
        GWrite32(base, enemies[1] + kSolo, 0);
        g_reassignedReserve = enemies[2];
        g_reserveInput = GRead32(base, enemies[2] + kUsesCpuInput);
        g_reserveTeam = GRead32(base, enemies[2] + kTeam);
        g_spawnPartner = false;
    }
    else
    {
        unsigned removed = 0;
        std::array<uint32_t,4> health{};
        for (unsigned i = 0; i < enemies.size(); ++i)
        {
            health[i] = GRead32(base, enemies[i]+kLife);
            if (g_stage.Active(i) && tekken_force::classic::AdvanceDefeat(
                    g_enemies[i].defeatedFrames, health[i], GRead32(base, enemies[i] + kOnStage)))
                removed |= 1u << i;
        }
        const float x = along-g_stage.origin;
        const float z = -FloorDepth(ReadFloat(base,player)-g_camera.centerX,
                                   ReadFloat(base,player+8)-g_camera.centerZ);
        const uint32_t life = GRead32(base,player+kLife);
        const unsigned oldClock = g_stage.frames;
        const unsigned oldMeal = g_stage.eating;
        const auto oldDefeated = g_stage.defeated;
        const auto oldStep = tekken_force::StageHud::ResultStep(g_stage.resultTicks);
        g_stage.Tick(x,z,life,removed,health);
        if (oldDefeated != g_stage.defeated && g_stage.timeFlash && !g_stage.Finished())
            tekken_force::classic::sound::Knockout();
        if (oldStep != tekken_force::StageHud::ResultStep(g_stage.resultTicks))
            tekken_force::classic::sound::Tally();
        if (previous == tekken_force::Phase::Fight && g_stage.phase == tekken_force::Phase::Advance)
            tekken_force::classic::sound::Advance();
        if (previous != tekken_force::Phase::Clear && g_stage.phase == tekken_force::Phase::Clear)
            tekken_force::classic::sound::Clear();
        if (g_stage.frames != oldClock && g_stage.frames && g_stage.frames <= 300 &&
            !(g_stage.frames % 60) && !g_stage.Finished())
            tekken_force::classic::sound::Countdown(int(g_stage.frames/60));
        if (oldMeal == 16 && g_stage.eating == 15) tekken_force::classic::sound::Chicken();
        spawn = g_stage.spawned;
        if (!g_replayGate && g_replayPairCursor < 0 && g_run.Reward(g_stage))
        {
            g_run.saveFailed = !tekken_force::SaveClassicProgress(g_run.progress);
            std::fprintf(stderr,"[classic] progress=%u saved=%d\n",g_run.progress,int(!g_run.saveFailed));
        }
        const uint32_t healed = g_stage.Collect(x,z,life,GRead8(base,player+kPosture) < kFirstDownedPosture);
        if (g_stage.eating == 60 && !g_stage.Finished()) tekken_force::classic::sound::Pickup();
        if (healed != life)
        {
            GWrite32(base,player+kLife,healed);
            GWrite32(base,player+kLife+4,std::max(healed,GRead32(base,player+kLife+4)));
        }
    }
    if (g_stage.Boss() && (spawn & (1u << tekken_force::Stage::bossSlot)))
        tekken_force::classic::sound::Gate();
    if (previous != g_stage.phase)
    {
        if (g_stage.phase == tekken_force::Phase::Lost)
            tekken_force::classic::sound::Lost();
        g_wake = {};
        g_classicFall = {};
        g_attackOwner = -1;
        g_turnFrames = g_nextAttacker = 0;
        g_target = 0;
        g_secondary = {};
        g_focus = {};
        g_commit = {};
        for (auto& ai : g_enemies)
        {
            ai.followupTick = 0;
            ai.classicAttack = 0;
            ai.swing = {};
            ai.recoverUntil = 0;
            ai.strikePending = ai.committed = false;
            ai.basis = {};
        }
        if (previous == tekken_force::Phase::Advance)
        {
            const bool crossing = g_stage.phase == tekken_force::Phase::Fight && !g_stage.Boss() &&
                g_stride.frame && g_stride.last + 1 == g_cameraTick;
            g_controls.LeaveAdvance((TekkenForceReadButtons() & 0x0200u) != 0,
                crossing && g_arenaRun && g_stride.running, crossing && !g_stride.running);
        }
        else g_controls = {};
        g_depthTap = {};
        g_lateralStride = {};
        g_stepDirection = 0;
        g_controls.freeMovement = g_stage.phase == tekken_force::Phase::Advance;
        g_targetAction = tekken_force::TargetAction::None;
    }
    for (unsigned i = 0; i < enemies.size(); ++i)
    {
        const uint32_t enemy = enemies[i];
        if (!g_stage.Active(i)) GWrite32(base, enemy + kOnStage, 0);
        if (!(spawn & (1u << i))) continue;
        g_enemies[i] = {};
        g_enemies[i].generation = ++g_generation;
        g_classicRecoil[i + 1] = {};
        g_motion[i + 1] = {};
        g_walkMotion[i + 1] = {};
        g_entryMotion[i] = {};
        g_bodyMotion[i + 1] = {};
        const auto& entry = g_stage.actors[i];
        ActivateEnemy(ctx,base,enemy,player,entry.along,entry.depth);
        GWrite32(base,enemy+108,entry.life);
        CallOnFighter(ctx, base, __imp__sub_824D0D58, enemy + kLife - 4);
        if (enemy == kPracticeExtra)
        {
            const uint32_t models = GRead32(base, kFighterModels);
            if (models) CallOnFighter(ctx, base, __imp__sub_82446208, models, 4);
        }
    }
    if ((spawn || previous != g_stage.phase) && std::getenv("TTT2_TF_DIAG"))
        std::fprintf(stderr, "[tf-stage] wave=%u phase=%d active=%u spawn=%u ko=%u hp=%u\n",
                     g_stage.wave + 1, int(g_stage.phase), g_stage.active, spawn,
                     g_stage.defeated, GRead32(base, player + kLife) >> 16);
    if (spawn)
    {
        for (auto& enemy : g_enemies) enemy.support = {};
        SaveBodyPositions(base);
    }
}

namespace {
bool ProjectMarker(const std::array<float,3>& marker, float& x, float& y);

// A projected torso sample estimates framing, without claiming to detect
// occlusion. Keep the slot and generation in the trace for attribution.
bool TorsoProjected(uint8_t* base, uint32_t fighter)
{
    if (!fighter || !g_camera.ready) return false;
    float x, y;
    return ProjectMarker(CameraTorso(base,fighter),x,y);
}

bool TorsoInFrame(uint8_t* base, uint32_t fighter)
{
    // The existing live-body check excludes defeated actors. Record
    // projection independently so the player's KO pose can be checked.
    return SolidBody(base,fighter) && TorsoProjected(base,fighter);
}
}

// One record on the simulation thread. The pose sample carries its own tick
// because the native model hook can follow the camera commit.
void TraceGameplay(uint8_t* base, int x, int z)
{
    static FILE* out = [] {
        const char* path = std::getenv("TTT2_TF_GAMEPLAY_TRACE");
        return path && *path ? std::fopen(path,"w") : nullptr;
    }();
    static uint64_t last = ~uint64_t(0);
    if (!out || last == g_cameraTick) return;
    last = g_cameraTick;
    const auto p = PlayerFighter(base);
    const auto enemies = Enemies(base);
    const auto& body = g_bodyMotion[0];
    const auto& camera = g_camera.horizontal;
    const auto slot = std::find(enemies.begin(),enemies.end(),g_target);
    const int target = !g_target || slot == enemies.end() ? -1 : int(slot-enemies.begin());
    const char* motion = !CanWalk(base,p) ? "native" : NativeDuelLocomotion() ? "duel" :
                         g_controls.freeMovement ? "free" : g_controls.Steering() ? "entry" : "step";
    std::fprintf(out,R"({"tick":%llu,"arena":%d,"wave":%u,"phase":%d,"score":%u,"gate":%.2f,)"
        R"("hp":%u,"motion":"%s","axes":[%d,%d],"rb":%d,"request":[%.2f,%.2f],"accepted":[%.2f,%.2f],)"
        R"("root":[%.2f,%.2f],"visible":[%.2f,%.2f],"poseTick":%llu,"move":%u,"frame":%u,)"
        R"("free":%d,"pin":%d,"pending":%d,"committed":%d,"basis":%.4f,"commitGen":%u,)"
        R"("canWalk":%d,"wakeProtected":%d,"chapter":%d,"scroll":%.1f,"frames":%u,"event":%d,"wait":%d,"boss":%d,"ready":%d,"turnDelay":%u,"playerInFrame":%d,"down":%d,)"
        R"("playerTorsoProjected":%d,"resultTicks":%u,"pitch":%d,"pitchGoal":%d,"along":%.2f,"depth":%.2f,"facing":%.4f,"target":%d,"generation":%u,"owner":%d,"camera":%d,"velocity":%.3f,"enemies":[)",
        (unsigned long long)last,g_stage.arena,g_stage.wave+1,int(g_stage.phase),g_stage.score,
        g_stage.gate-StageAlong(base,p),GRead32(base,p+kLife)>>16,motion,x,z,int(g_rbEvent),
        g_requested.x,g_requested.z,g_accepted.x,g_accepted.z,ReadFloat(base,p),ReadFloat(base,p+8),
        body.lastVisible.x,body.lastVisible.z,(unsigned long long)body.visibleTick,
        GRead32(base,p+280),GRead32(base,p+212),int(g_controls.freeMovement),int(g_focus.pinned),int(g_focus.pending),
        int(g_commit.active),g_commit.angle,g_commit.target.generation,
        int(CanWalk(base,p)),int(g_wake.waiting),g_stage.chapter,g_stage.scroll,g_stage.frames,g_stage.cursor,g_stage.wait,int(g_stage.Boss()),int(g_stage.CanContinue()),
        g_attackOwner < 0 ? 0u : g_cpu[CpuSlot(g_attackOwner)].delay,int(TorsoInFrame(base,p)),
        int(GRead8(base,p+kPosture) >= kFirstDownedPosture),int(TorsoProjected(base,p)),g_stage.resultTicks,g_stage.camera.pitch,g_stage.camera.pitchGoal,
        StageAlong(base,p)-g_stage.origin,
        -FloorDepth(ReadFloat(base,p)-g_camera.centerX, ReadFloat(base,p+8)-g_camera.centerZ),
        ReadFloat(base,p+184),target,
        target<0 ? 0 : g_enemies[target].generation,g_attackOwner,int(camera.mode),camera.velocity);
    for (unsigned i=0; i<enemies.size(); ++i)
    {
        const auto e=enemies[i];
        const auto& ai=g_enemies[i];
        const auto& cpu=g_cpu[CpuSlot(i)];
        const float dx=e ? ReadFloat(base,e)-ReadFloat(base,p) : 0;
        const float dz=e ? ReadFloat(base,e+8)-ReadFloat(base,p+8) : 0;
        const auto& b=g_bodyMotion[i+1];
        float penetration = 0;
        if (SolidBody(base,e) && b.visibleTick == body.visibleTick)
        {
            for (const auto& a : body.core)
                for (const auto& other : b.core)
                {
                    const float gap = std::hypot(body.lastVisible.x+a.offset.x-b.lastVisible.x-other.offset.x,
                                                 body.lastVisible.z+a.offset.z-b.lastVisible.z-other.offset.z);
                    penetration = std::max(penetration,tekken_force::HorizontalContactRadius(a,other)-gap);
                }
        }
        const char* role = !SolidBody(base,e) ? "inactive" : ai.entering ? "entry" :
            int(i) != g_attackOwner ? (ai.disengageFrames ? "disengage" : "support") :
            ai.phase == EnemyPhase::Approach ? "approach" :
            ai.phase == EnemyPhase::Windup ? "windup" :
            (ai.strikePending || ai.strikeTick == last || ai.followupSent == last) ? "strike" : "recovery";
        std::fprintf(out,R"(%s{"role":"%s","inFrame":%d,"id":%u,"gen":%u,"live":%d,"hp":%u,"along":%.2f,"depth":%.2f,"range":%.2f,)"
            R"("onStage":%u,"koTicks":%u,"autoRunAttack":%d,"move":%u,"frame":%u,"posture":%u,"fall":%d,)"
            R"("rank":%d,"cpuDelay":%u,"partnerDelay":%d,"partnerHold":%d,"cpuRate":%u,"cpuRoll":%u,"classicAttack":%d,)"
            R"("decision":%d,"command":%u,"chain":%u,"chainLimit":%u,"approachAge":%u,)"
            R"("phase":%d,"entry":%d,"path":[%.2f,%.2f],"blocked":%u,"timer":%u,"strike":%d,"follow":%llu,)"
            R"("sent":%d,"followThrough":%d,"coreOverlap":%.2f,"visible":[%.2f,%.2f],"poseTick":%llu,"facing":%.4f})",
            i ? "," : "",role,int(TorsoInFrame(base,e)),e,ai.generation,int(SolidBody(base,e)),e ? GRead32(base,e+kLife)>>16 : 0,
            dx*g_camera.rightX+dz*g_camera.rightZ,FloorDepth(dx,dz),std::hypot(dx,dz),
            e ? GRead32(base,e+kOnStage) : 0,ai.defeatedFrames,
            int(e && g_stage.Boss() && i == tekken_force::Stage::bossSlot &&
                tekken_force::AutomaticRunAttack(MoveName(base,GRead32(base,e+280)))),
            e ? GRead32(base,e+280) : 0,
            e ? GRead32(base,e+212) : 0,e ? unsigned(GRead8(base,e+kPosture)) : 0,
            int(ai.extraDefeat.requested),g_stage.actors[i].rank,cpu.delay,cpu.partnerDelay,cpu.partnerHold,
            cpu.rate,ai.cpuRoll,ai.classicAttack,int(cpu.decision),ai.command,ai.chain,EnemyPace().chainLimit,
            ai.approachAge,int(ai.phase),
            int(ai.entering),ai.path.x,ai.path.z,ai.blocked,ai.framesLeft,int(ai.strikeTick==last),
            (unsigned long long)ai.followupTick,int(ai.followupSent==last),int(ai.swing.followThrough),penetration,b.lastVisible.x,b.lastVisible.z,
            (unsigned long long)b.visibleTick,e ? ReadFloat(base,e+184) : 0.f);
    }
    std::fprintf(out,R"(],"animationTick":%llu,"animationTarget":%u,"poseTarget":%u,"link":%u,"aim":%d,"yaw":%d,"run":%d,"marker":[%.5f,%.5f],"cores":[)",
        (unsigned long long)g_poseSample.tick,g_poseSample.animation,g_poseSample.pose,
        GRead32(base,p+kOpponent),int(int16_t(GRead16(base,p+188))),
        int(int16_t(GRead16(base,p+190))),int(tekken_force::ForwardRun(MoveName(base,GRead32(base,p+280)))),
        g_markerX,g_markerY);
    for (unsigned i=0; i<g_bodyMotion.size(); ++i)
    {
        const auto& b=g_bodyMotion[i];
        const auto& s=b.core[0];
        const auto& t=b.core[1];
        std::fprintf(out,"%s[%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f]",i?",":"",
            s.offset.x,s.offset.z,s.radius,s.height,t.offset.x,t.offset.z,t.radius,t.height);
    }
    std::fprintf(out, R"(],"sweptPose":[%.2f,%.2f],"single":%d,"shapes":%u,"posture":%u})" "\n",
        body.sweptPose.x,body.sweptPose.z,int(g_commit.singleButton),
        unsigned(GRead8(base,p+890)),unsigned(GRead8(base,p+kPosture)));
    std::fflush(out);
}

// Resolve custom movement before the guest prepares this frame's hit volumes.
PPC_FUNC(sub_82320AC8)
{
    ++g_cameraTick;
    g_camera.input = {};
    g_requested = g_accepted = {};
    if (InPractice(base) && g_camera.ready)
    {
        if (!TekkenForceTransitioning()) TekkenForceBlankScreen(false);
        if (g_spawnPartner) g_fullRoster = FullRosterRequested(base);
        const uint32_t player = PlayerFighter(base);
        const auto enemies = Enemies(base);
        if (player && enemies[0])
        {
            ResolveNativeBodyMotion(ctx, base);
            if (!NativeDuelLocomotion()) ReconcileWalk(ctx, base, player, g_motion[0]);
            ConstrainArenaDepth(ctx,base,player);
            if (g_fullRoster) UpdateStage(ctx, base, player, enemies);
            UpdateTarget(base, player);
            // Arena steering owns the distance. Transition the native animation
            // once and leave its regular run loop in charge of frame timing.
            if (!g_stage.Finished() && !Defeated(base,player))
            {
                const auto moveset = GRead32(base,player+136);
                const bool run = tekken_force::ForwardRun(MoveName(base,GRead32(base,player+280)));
                const bool sprint = g_controls.running;
                if (moveset && sprint && !run && CanWalk(base,player))
                {
                    const auto entry = ForwardRunEntry(base,moveset);
                    if (entry) CallOnFighter(ctx,base,__imp__sub_823165C8,player,
                        (entry-GRead32(base,moveset+416))/112);
                }
                else if (moveset && run && !sprint && g_arenaRun)
                    CallOnFighter(ctx,base,__imp__sub_823165C8,player,GRead16(base,moveset+138));
                g_arenaRun = sprint;
            }
            if (!g_controls.depthMotion || g_controls.freeMovement) g_stepDirection = 0;
            if (!g_stage.Finished() && !Defeated(base,player) && CanWalk(base,player)) MovePlayer(ctx,base,player);
            TekkenForceTraceCamera("follow-input",base,RenderCamera(base),player,g_cameraTick,
                g_camera.eye.data(),g_camera.target.data());
            if (TekkenForceLegacyCamera()) UpdateCameraFollow(base);
            if (g_stage.phase == tekken_force::Phase::Fight)
            {
                g_wake.Sample(GRead8(base,player+kPosture), CanWalk(base,player), GRead8(base,player+890));
                if (ClassicProtectFall(base,player)) g_wake.waiting = true;
            }
            if (!g_stage.Finished()) ScheduleAttack(base, player, enemies);
            for (unsigned i = 0; i < enemies.size(); ++i)
            {
                const uint32_t enemy = enemies[i];
                if (!enemy || !GRead32(base, enemy + kOnStage)) continue;
                if (g_entryMotion[i].fighter == enemy && g_enemies[i].entering &&
                    GRead32(base, enemy + kLife) == g_enemies[i].entryLife)
                {
                    // Practice can also reposition the CPU between battle ticks.
                    SetFloorPosition(ctx, base, enemy, g_entryMotion[i].x, g_entryMotion[i].z);
                }
                ReconcileWalk(ctx, base, enemy, g_motion[i + 1]);
                ConstrainArenaDepth(ctx,base,enemy);
                UpdateEnemy(ctx, base, enemy, player, g_enemies[i], i);
                g_entryMotion[i] = {};
                if (g_enemies[i].entering)
                    g_entryMotion[i] = {enemy, ReadFloat(base, enemy), ReadFloat(base, enemy + 8), true};
            }
            SeparateEnemies(ctx,base,enemies);
            const uint32_t actors[] = {player,enemies[0],enemies[1],enemies[2],enemies[3]};
            int horizontal, depth;
            TekkenForceReadMoveAxes(horizontal,depth);
            // Steering chooses the direction. The commit can cancel a
            // released stride before the model samples the next offset.
            g_bodyMotion[0].walkIntent = depth ? 0 : horizontal;
            if (!g_controls.freeMovement) depth=g_controls.depthMotion;
            for (unsigned i=0;i<g_walkMotion.size();++i)
            {
                const uint32_t actor=actors[i];
                g_walkMotion[i]={};
                if (!actor || Defeated(base,actor) || !CanWalk(base,actor)) continue;
                if (!i && NativeDuelLocomotion()) continue;
                const bool moving=i ? g_enemies[i-1].walking : horizontal || depth;
                if (moving || NativeWalk(base,actor))
                    g_walkMotion[i]={actor,ReadFloat(base,actor),ReadFloat(base,actor+8),true,
                        GRead32(base,actor+kLife)};
            }
        }
    }
    __imp__sub_82320AC8(ctx, base);
}

PPC_FUNC(sub_822CDA88)
{
    const bool registerExtra = InPractice(base) && FullRosterRequested(base);
    const uint32_t saved = registerExtra ? GRead32(base, kFifthFighterSlot) : 0;
    if (registerExtra) GWrite32(base, kFifthFighterSlot, kPracticeExtra);
    __imp__sub_822CDA88(ctx, base);
    if (registerExtra) GWrite32(base, kFifthFighterSlot, saved);
    if (!InPractice(base) || !g_camera.ready) return;
    const auto enemies = Enemies(base);
    const uint32_t actors[] = { PlayerFighter(base), enemies[0], enemies[1], enemies[2], enemies[3] };
    for (unsigned i = 0; i < g_motion.size(); ++i)
    {
        const uint32_t fighter = actors[i];
        if (!fighter) continue;
        if (g_walkMotion[i].fighter == fighter && g_walkMotion[i].walking &&
            GRead32(base,fighter+kLife) == g_walkMotion[i].life && CanWalk(base,fighter))
        {
            // Arena steering owns walk displacement; the native cycle owns
            // the pose. Keep native attack lunges and hit/guard knockback.
            SetFloorPosition(ctx,base,fighter,g_walkMotion[i].x,g_walkMotion[i].z);
        }
        if (i && g_entryMotion[i - 1].fighter == fighter && g_entryMotion[i - 1].walking &&
            GRead32(base, fighter + kLife) == g_enemies[i - 1].entryLife && !Defeated(base, fighter))
        {
            // Native run root motion assumes a duel opponent and can snap to it.
            // Keep the run pose, but let arena movement own the entrance distance.
            SetFloorPosition(ctx, base, fighter, g_entryMotion[i - 1].x, g_entryMotion[i - 1].z);
        }
        ConstrainArenaDepth(ctx,base,fighter);
    }
    ResolveNativeBodyMotion(ctx, base);
    if (g_fullRoster && actors[0] && !g_spawnPartner)
    {
        auto p = FloorPosition(base,actors[0]);
        auto bounded = p;
        ClassicWalls(bounded.x,bounded.z);
        if (bounded.x != p.x || bounded.z != p.z)
        {
            SetFloorPosition(ctx,base,actors[0],bounded.x,bounded.z);
            g_bodyMotion[0].position = bounded;
        }
    }
    for (unsigned i = 0; i < g_motion.size(); ++i)
    {
        const uint32_t fighter = actors[i];
        if (!fighter) continue;
        ClassicApplyReaction(ctx,base,fighter,i);
        g_motion[i].fighter = fighter;
        g_motion[i].x = ReadFloat(base, fighter);
        g_motion[i].z = ReadFloat(base, fighter + 8);
        g_motion[i].life = GRead32(base,fighter+kLife);
    }
    // Commit camera travel after native pose/movement reconciliation. A render
    // publication may happen more than once; it must never advance follow.
    if (!TekkenForceLegacyCamera())
    {
        const uint32_t player=PlayerFighter(base);
        if(!CanWalk(base,player) || (NativeDuelLocomotion() && NativeWalk(base,player)))
            g_cameraCombatFrames=18;
        if(g_cameraCombatFrames)
        {
            g_camera.horizontal.ObserveCombat(ReadFloat(base,player)*g_camera.rightX+
                ReadFloat(base,player+8)*g_camera.rightZ,g_cameraTick);
            --g_cameraCombatFrames;
        }
        UpdateCameraFollow(base);
    }
    // Damage lands after the steering decision. Retire the HUD identity on
    // that tick, keeping any in-flight attack independent of reacquisition.
    if (g_target && !SolidBody(base,g_target))
    {
        g_target = 0;
        g_focus.selected = {};
        g_focus.pinned = false;
    }
    TekkenForcePublishOverlay(base);
    int x, z;
    TekkenForceReadMoveAxes(x,z);
    auto& playerMotion = g_bodyMotion[0];
    const auto intent = tekken_force::CommittedWalkIntent(playerMotion.walkIntent,x,z);
    if (intent != playerMotion.walkIntent && LookTraceLevel() == 2)
        std::fprintf(stderr,"[tf-walk-stop] %llu %d\n",
            (unsigned long long)g_cameraTick,playerMotion.walkIntent);
    playerMotion.walkIntent = intent;
    playerMotion.idleDirection = tekken_force::IdleDirection(intent,x,z);
    TraceGameplay(base,x,z);
    TekkenForceTraceCamera("follow-commit",base,RenderCamera(base),PlayerFighter(base),g_cameraTick,
        g_camera.eye.data(),g_camera.target.data());
}

// Allow the native KO flags and KO reaction for both fighters. Leave Practice's
// round flow in place so the player can still reset the encounter.
PPC_FUNC(sub_825B75B0)
{
    const uint32_t lr = uint32_t(ctx.lr);
    if ((lr == 0x822E8020u || lr == 0x822E2DACu) && InPractice(base) &&
        (IsEnemy(base, ctx.r31.u32) || ctx.r31.u32 == PlayerFighter(base)))
    {
        ctx.r3.u32 = 0;
        return;
    }
    __imp__sub_825B75B0(ctx, base);
}

// The Practice controller selects its existing "Off" floor action until the
// position reset restores the defeated fighter's life.
PPC_FUNC(sub_823A9D88)
{
    if (ctx.lr == 0x82304958u && InPractice(base))
    {
        const uint32_t enemy = ctx.r31.u32;
        if (IsEnemy(base, enemy) && Defeated(base, enemy))
        {
            ctx.r3.u64 = 13;
            return;
        }
    }
    __imp__sub_823A9D88(ctx, base);
}

// Practice supplies held and newly pressed buttons for the CPU fighter here.
// Keep its standing and get-up logic and issue the chosen command after windup.
PPC_FUNC(sub_823AC118)
{
    const uint32_t fighter = ctx.r4.u32, held = ctx.r5.u32, pressed = ctx.r6.u32;
    __imp__sub_823AC118(ctx, base);
    if (!InPractice(base) || !g_camera.ready || !ctx.r3.u32 || !fighter || !held || !pressed) return;
    const auto enemies = Enemies(base);
    const auto slot = std::find(enemies.begin(), enemies.end(), fighter);
    if (slot == enemies.end() || Defeated(base, fighter)) return;
    if (fighter == kPracticeExtra && GRead32(base, fighter + 212) >= 32)
    {
        // Drive the extra actor's recovery with its native floor moves.
        if (ExtraInMove(base, kCombotFaceUp)) CallOnFighter(ctx, base, __imp__sub_823165C8, fighter, kCombotRiseFaceUp);
        if (ExtraInMove(base, kCombotFaceDown)) CallOnFighter(ctx, base, __imp__sub_823165C8, fighter, kCombotRiseFaceDown);
    }
    auto& enemy = g_enemies[slot - enemies.begin()];
    const unsigned cpuSlot = CpuSlot(unsigned(slot - enemies.begin()));
    const auto registerStrike = [&](bool reload = true) {
        // Keep one candidate draw per strike even for non-locking
        // buttons. Changing a timer must not shift all later decisions.
        const unsigned roll = g_cpuRandom.Draw(3);
        const unsigned wait = g_stage.Boss() ? roll : tekken_force::classic::OpeningWait(
            roll,g_stage.chapter,g_stage.actors[slot-enemies.begin()].rank,cpuSlot == 1,
            g_cpu[cpuSlot].strikes,enemy.againstIdle,enemy.classicAttack);
        g_cpu[cpuSlot].Strike(EnemyPace(),wait,g_cpu[1-cpuSlot],reload);
    };
    const uint32_t player = PlayerFighter(base);
    const int miss = enemy.swing.link ? enemy.swing.pendingMiss : 0;
    const auto legal = [&] {
        if (g_attackOwner != slot-enemies.begin() || g_stage.phase != tekken_force::Phase::Fight ||
            !SolidBody(base,player) || !SolidBody(base,fighter)) return false;
        // 305 can still be in posture 25 on the last recovery frame.
        // Only the verified original motion can finish the missed link.
        if (GRead8(base,fighter+kPosture) >= kFirstDownedPosture &&
            !(miss && ReleasedSoldier(base,fighter,enemy))) return false;
        if (miss)
            return !g_stage.Boss() && enemy.committed && enemy.generation == enemy.swing.generation &&
                GRead32(base,fighter+kLife) == enemy.swing.life && LoadedCombot(base,fighter) &&
                tekken_force::classic::SoldierEntry(fighter,miss,
                    [&](unsigned at) { return GRead32(base,at); },
                    [&](unsigned at) { return GRead16(base,at); },
                    [&](unsigned move) { return MoveName(base,move); }) != 0;
        if (g_wake.waiting || GRead8(base,player+kPosture) >= kFirstDownedPosture) return false;
        const float x=ReadFloat(base,player)-ReadFloat(base,fighter);
        const float z=ReadFloat(base,player+8)-ReadFloat(base,fighter+8);
        if (g_stage.Boss() && enemy.basis.generation == enemy.generation &&
            enemy.basis.life == GRead32(base,fighter+kLife) &&
            (tekken_force::classic::DoctorProbe(g_stage.chapter,enemy.attacks,enemy.entryAge,std::hypot(x,z)) ||
             (enemy.basis.along*(x*g_camera.rightX+z*g_camera.rightZ) > 0 &&
              tekken_force::classic::OpeningPalm(g_stage.chapter,GRead32(base,fighter+84),
                  enemy.attacks,FloorDepth(x,z),std::hypot(x,z)))))
            return true;
        if (g_stage.Boss() && enemy.pressureStart &&
            tekken_force::classic::GateFlank(g_stage.chapter,enemy.attacks,GRead32(base,fighter+84)) &&
            enemy.basis.generation == enemy.generation &&
            enemy.basis.life == GRead32(base,fighter+kLife) &&
            enemy.basis.along*(x*g_camera.rightX+z*g_camera.rightZ) > 0)
            return tekken_force::classic::CloseFlank(x*g_camera.rightX+z*g_camera.rightZ,
                FloorDepth(x,z),std::hypot(x,z));
        if (enemy.pressureStart && !g_stage.Boss() && LoadedCombot(base,fighter))
            return enemy.basis.generation == enemy.generation && enemy.basis.life == GRead32(base,fighter+kLife) &&
                   CanPressure(base,fighter,player,enemy);
        return enemy.basis.Allows(enemy.generation,GRead32(base,fighter+kLife),true,
            x*g_camera.rightX+z*g_camera.rightZ,FloorDepth(x,z),
            PlayerBlocksApproach(fighter,player,x,z,std::hypot(x,z)),kEnemyStrikeRange);
    };
    if (enemy.followupTick && g_cameraTick >= enemy.followupTick)
    {
        const bool due = g_cameraTick == enemy.followupTick;
        enemy.followupTick = 0;
        const bool sameMove = enemy.committedMove && enemy.committedMove == GRead32(base,fighter+280);
        if (due && enemy.committed && sameMove && legal())
        {
            enemy.followupSent = g_cameraTick;
            enemy.command = 0x8000u;
            ++enemy.chain;
            ++enemy.attacks;
            registerStrike();
            GWrite32(base, held, (GRead32(base, held) & ~(kAttackButtons | kDirectionButtons)) | 0x8000u);
            GWrite32(base, pressed, (GRead32(base, pressed) & ~(kAttackButtons | kDirectionButtons)) | 0x8000u);
            return;
        }
    }
    if (!CanWalk(base, fighter))
    {
        if (!ReleasedSoldier(base,fighter,enemy)) return;
        if (enemy.swing.link && (!enemy.strikePending || g_attackOwner != slot-enemies.begin())) return;
        if (!enemy.strikePending || !enemy.swing.link)
        {
            if (enemy.swing.window.neutral && g_cameraTick >= enemy.recoverUntil && !enemy.followupTick)
            {
                CallOnFighter(ctx,base,__imp__sub_823165C8,fighter,kCombotIdle);
                enemy.swing = {};
            }
            return;
        }
    }
    GWrite32(base, held, GRead32(base, held) & ~(kAttackButtons | kDirectionButtons));
    GWrite32(base, pressed, GRead32(base, pressed) & ~(kAttackButtons | kDirectionButtons));
    if (!GRead32(base, fighter + kOnStage) || g_stage.Finished()) return;
    if (enemy.strikePending && g_attackOwner == slot - enemies.begin())
    {
        enemy.strikePending = false;
        if (!legal())
        {
            enemy.phase = EnemyPhase::Approach;
            enemy.swing.link = false;
            enemy.pressureStart = false;
            enemy.chain = 0;
            enemy.framesLeft = 0;
            return;
        }
        g_turnFrames = 0;
        enemy.committed = true;
        enemy.attackObserved = enemy.directStrike = false;
        enemy.committedMove = 0;
        const auto& supporting = g_enemies[3];
        const tekken_force::classic::SoldierOpening openingContext{
            !g_stage.Boss() && !cpuSlot && g_stage.Active(3) &&
                tekken_force::classic::LaunchPursuit(g_stage.chapter,g_stage.actors[0].rank,
                    enemy.previousAction,enemy.attacks,enemy.againstIdle,
                    GRead32(base,player+kLife) < enemy.playerLife,g_cameraTick-enemy.strikeTick),
            !g_stage.Boss() && !cpuSlot && g_stage.Active(3) && supporting.previousAction == 355 &&
                supporting.againstIdle && g_cameraTick <= supporting.previousUntil,
            !g_stage.Boss() && !cpuSlot && g_stage.Active(3) && enemy.attacks == 1 &&
                supporting.previousAction == 3808 && supporting.attacks == 1 &&
                g_cameraTick-supporting.strikeTick <= 125
        };
        enemy.riseProbe = openingContext.afterLaunch;
        enemy.strikeTick = g_cameraTick;
        if (!miss) FaceForStrike(base, fighter, player);
        const bool opening = g_cpu[cpuSlot].strikes == 0;
        if (g_cameraTick > enemy.previousUntil) enemy.previousAction = 0;
        const unsigned count = enemy.attacks++;
        ++enemy.chain;
        const bool guarded = enemy.swing.contact && enemy.playerLife == GRead32(base,player+kLife);
        const bool previousLanded = GRead32(base,player+kLife) < enemy.playerLife;
        const bool diveLanded = g_stage.chapter == 4 && count >= 2 && previousLanded;
        enemy.playerLife = GRead32(base,player+kLife);
        enemy.swing = {};
        enemy.recoverUntil = 0;
        const float range = std::hypot(ReadFloat(base,player)-ReadFloat(base,fighter),
                                       ReadFloat(base,player+8)-ReadFloat(base,fighter+8));
        const unsigned draw = g_cpuRandom.MoveDraw();
        const bool doctor = g_stage.Boss() && g_stage.chapter == 4;
        const bool roster = g_stage.Boss() && !doctor;
        const auto& spawn = g_stage.actors[slot - enemies.begin()];
        const bool rising = enemy.downTick && g_cameraTick-enemy.downTick <= 36;
        int horizontal=0, vertical=0;
        TekkenForceReadMoveAxes(horizontal,vertical);
        enemy.againstIdle = !horizontal && !vertical && !(TekkenForceReadButtons() & kAttackButtons);
        if (doctor && count && range > 1.f)
            enemy.approachAxis = {(ReadFloat(base,player)-ReadFloat(base,fighter))/range,
                                  (ReadFloat(base,player+8)-ReadFloat(base,fighter+8))/range};
        enemy.classicAttack = miss ? miss : doctor ? tekken_force::classic::DoctorPressure(
                tekken_force::classic::DoctorMove(count,draw),enemy.command,diveLanded,range,count) :
            roster ? 0 : tekken_force::classic::SoldierMove(range, draw, g_stage.chapter,
                spawn.rank, fighter == kPracticeExtra, opening || (!count && spawn.rank >= 2),
                enemy.dashStart && enemy.consecutiveRun >= 6,enemy.chain,enemy.previousAction,
                rising,enemy.againstIdle,guarded,openingContext);
        if (!miss && g_moveProbe >= 0 && !g_stage.Boss() && g_stage.chapter == 3 &&
            unsigned(g_moveProbe) < std::size(kProbeActions))
        {
            // Retry the first RK if it lost the lane or the turn. The
            // second RK must come through the real 376 continuation.
            const int desired = kProbeActions[g_moveProbe];
            if (desired == 3805 && enemy.classicAttack != 3805)
                enemy.classicAttack = 376;
            else if (desired != 305 || (enemy.dashStart && enemy.consecutiveRun >= 6))
            {
                enemy.classicAttack = desired;
                ++g_moveProbe;
            }
        }
        const auto sourceInput = tekken_force::classic::ChainInput(enemy.previousAction,enemy.classicAttack,draw);
        const bool reload = enemy.classicAttack != 3805 &&
            tekken_force::classic::ReloadAttack(sourceInput,!g_stage.Boss() && enemy.chain > 1);
        registerStrike(reload);
        if (std::getenv("TTT2_TF_DIAG") && !g_stage.Boss())
            std::fprintf(stderr,"[tf-pressure] tick=%llu slot=%u chain=%u input=%04X reload=%d dash=%u\n",
                         (unsigned long long)g_cameraTick,cpuSlot,enemy.chain,sourceInput,int(reload),
                         enemy.dashStart ? enemy.consecutiveRun : 0u);
        enemy.guardedKick = false;
        enemy.previousAction = enemy.classicAttack;
        const uint32_t strike = roster ?
            tekken_force::classic::GateCommand(g_stage.chapter,GRead32(base,fighter+84),
                count,enemy.command,range,tekken_force::classic::BossCommand(GRead32(base,fighter+84),count,draw)) :
            tekken_force::classic::SoldierCommand(enemy.classicAttack);
        if (roster) enemy.palmBearing = false;
        if (g_stage.Boss() && count && !miss && (g_stage.chapter == 3 || doctor))
        {
            const auto* source = FighterBody(fighter);
            const auto* target = FighterBody(player);
            if (source && target && source->visibleTick == target->visibleTick &&
                g_cameraTick-source->visibleTick <= 1 && source->visibleLife == enemy.basis.life &&
                target->visibleLife == enemy.playerLife)
            {
                const float vx = target->lastVisible.x-source->lastVisible.x;
                const float vz = target->lastVisible.z-source->lastVisible.z;
                const float dot = vx*(ReadFloat(base,player)-ReadFloat(base,fighter)) +
                                  vz*(ReadFloat(base,player+8)-ReadFloat(base,fighter+8));
                const float gap = std::hypot(vx,vz);
                if (tekken_force::classic::GatePoseFacing(g_stage.chapter,GRead32(base,fighter+84),
                                                         strike,range,gap,dot))
                {
                    if (doctor) FaceDirection(base,fighter,vx,vz);
                    else enemy.palmBearing = true;
                    enemy.approachAxis = {vx/gap,vz/gap};
                }
            }
        }
        if (roster)
        {
            enemy.palmReset = g_stage.chapter == 3 && GRead32(base,fighter+84) == 13 &&
                tekken_force::classic::ResetPalm(enemy.command,enemy.launchRange,previousLanded,
                                                 enemy.palmBlocked,enemy.palmBearing);
            enemy.palmBlocked = false;
            enemy.launchRange = range;
        }
        enemy.command = strike;
        if (!g_stage.Boss() && LoadedCombot(base, fighter))
        {
            const auto entry = tekken_force::classic::SoldierEntry(fighter, enemy.classicAttack,
                [&](unsigned at) { return GRead32(base, at); },
                [&](unsigned at) { return GRead16(base, at); },
                [&](unsigned move) { return MoveName(base, move); });
            if (std::getenv("TTT2_TF_DIAG"))
                std::fprintf(stderr, "[classic-soldier] tick=%llu slot=%u model=%u rank=%d action=%d entry=%u\n",
                    (unsigned long long)g_cameraTick, cpuSlot, GRead32(base,fighter+88),
                    spawn.rank, enemy.classicAttack, entry);
            if (entry)
            {
                const uint32_t bank = GRead32(base,fighter+136);
                const uint32_t move = GRead32(base,bank+416) + entry*112;
                const auto window = tekken_force::classic::Recovery(enemy.classicAttack,cpuSlot != 0,sourceInput);
                if (enemy.classicAttack == 3805) enemy.command = 0; // continuation of the same RK input
                enemy.directStrike = true;
                enemy.swing = {move,enemy.generation,GRead32(base,fighter+kLife),enemy.classicAttack,
                               GRead32(base,move+104),window};
                enemy.swing.followThrough = miss != 0;
                enemy.recoverUntil = g_cameraTick + window.neutral;
                if (g_moveProbe >= 0)
                    std::fprintf(stderr, "[tf-probe] tick=%llu slot=%u action=%d move=%u first=%u last=%u link=%u neutral=%u\n",
                        (unsigned long long)g_cameraTick, cpuSlot, enemy.classicAttack, move,
                        GRead32(base,move+100),GRead32(base,move+104),window.link,window.neutral);
                enemy.previousUntil = g_cameraTick + std::max(window.neutral,window.link) + 45;
                const float scale = 1.f/std::max(range,1.f);
                enemy.launchRange = range;
                if (!miss) enemy.approachAxis = {(ReadFloat(base,player)-ReadFloat(base,fighter))*scale,
                                      (ReadFloat(base,player+8)-ReadFloat(base,fighter+8))*scale};
                CallOnFighter(ctx, base, __imp__sub_823165C8, fighter, entry);
                return;
            }
            if (fighter == kPracticeExtra)
            {
                // An installation without data006.bin can still use the
                // previously confirmed jab if this actor's bank has it.
                const auto bank = GRead32(base, fighter + 136);
                const auto active = GRead32(base, fighter + 272);
                const auto moves = GRead32(base, bank + 416);
                const auto jab = moves + 112 * kCombotJab;
                if (moves && active && GRead32(base, bank + 420) > kCombotJab &&
                    GRead32(base, active + 420) > kCombotJab && GRead32(base,jab+8) &&
                    GRead32(base,jab+60) >= 10 && GRead32(base,jab+60) <= 0xffff &&
                    !std::strcmp(MoveName(base,jab), "Kz_lp00"))
                {
                    enemy.classicAttack = 295;
                    enemy.command = 0x4000u;
                    CallOnFighter(ctx, base, __imp__sub_823165C8, fighter, kCombotJab);
                    return;
                }
            }
        }
        if (roster && strike == 0x4000u && enemy.chain < EnemyPace().chainLimit)
            enemy.followupTick = g_cameraTick + 7;
        GWrite32(base, held, GRead32(base, held) | strike);
        GWrite32(base, pressed, GRead32(base, pressed) | strike);
    }
    else if (!LoadedCombot(base, fighter))
    {
        // Normal characters use their own native walk and idle transitions.
        // Heihachi repeatedly enters He_shoryu2w when a lateral correction
        // near a downed opponent is also fed to the guest as forward. Keep
        // the floor steering, but send forward only on an actual approach.
        const bool adjusting = g_stage.Boss() && GRead32(base,fighter+84) == 13 &&
            std::hypot(ReadFloat(base,player) - ReadFloat(base,fighter),
                       ReadFloat(base,player+8) - ReadFloat(base,fighter+8)) <= kEnemyStrikeRange;
        if (enemy.walking && !adjusting) GWrite32(base, held, GRead32(base, held) | kWalkRight);
    }
    else if (enemy.walking)
    {
        if (enemy.entering)
        {
            const uint32_t moves = GRead32(base, GRead32(base, fighter + 136) + 416);
            const uint32_t move = GRead32(base, fighter + 280);
            if (move < moves + kCombotRun * 112 || move > moves + kCombotRunLast * 112)
                CallOnFighter(ctx, base, __imp__sub_823165C8, fighter, kCombotRun);
            return;
        }
        const uint32_t moves = GRead32(base, GRead32(base, fighter + 136) + 416);
        const uint32_t move = GRead32(base, fighter + 280);
        // Floor motion already accounted for contact. Change only the gait,
        // preserving the native entry -> movement -> loop transitions.
        if (g_fullRoster && g_stage.phase == tekken_force::Phase::Fight && !g_stage.Boss() &&
            !enemy.committed && !enemy.strikePending && !enemy.followupTick && !enemy.swing.link &&
            enemy.phase != EnemyPhase::Windup && !GRead8(base,fighter+890) && SolidBody(base,player))
        {
            const float dx = ReadFloat(base,player)-ReadFloat(base,fighter);
            const float dz = ReadFloat(base,player+8)-ReadFloat(base,fighter+8);
            const bool backing = tekken_force::classic::RetreatClip(move,moves);
            const bool retreat = tekken_force::classic::RetreatStep(enemy.path.x,enemy.path.z,
                dx*g_camera.rightX+dz*g_camera.rightZ,FloorDepth(dx,dz),backing);
            const unsigned side = tekken_force::classic::SideWalkClip(move,moves);
            const int rank = g_stage.actors[slot-enemies.begin()].rank;
            const unsigned lateral = retreat ? 0 : tekken_force::classic::SideWalk(rank,
                enemy.path.x,enemy.path.z,dx*g_camera.rightX+dz*g_camera.rightZ,FloorDepth(dx,dz),side);
            if ((side || lateral) && !retreat && CombotSideWalkBank(base,fighter))
            {
                if (lateral) enemy.gaitTick = g_cameraTick;
                // Avoid feeding vertical input into a jump or crouch.
                // The stage path already supplies the actual displacement.
                if (side != lateral)
                {
                    CallOnFighter(ctx,base,__imp__sub_823165C8,fighter,lateral ? lateral : kCombotApproach);
                    if (lateral && std::getenv("TTT2_TF_DIAG"))
                        std::fprintf(stderr,"[tf-sidewalk] tick=%llu slot=%u rank=%d entry=%u step=%.1f,%.1f\n",
                            (unsigned long long)g_cameraTick,cpuSlot,rank,lateral,enemy.path.x,enemy.path.z);
                }
                if (!lateral && fighter != kPracticeExtra)
                    GWrite32(base,held,GRead32(base,held) | kWalkRight);
                return;
            }
            if ((backing || retreat) && CombotRetreatBank(base,fighter))
            {
                if (retreat) enemy.gaitTick = g_cameraTick;
                if (backing != retreat)
                {
                    const auto entry = retreat ? tekken_force::classic::retreatFirst : kCombotApproach;
                    CallOnFighter(ctx,base,__imp__sub_823165C8,fighter,entry);
                    if (retreat && std::getenv("TTT2_TF_DIAG"))
                        std::fprintf(stderr,"[tf-retreat] tick=%llu slot=%u entry=%u from=%s step=%.1f,%.1f\n",
                            (unsigned long long)g_cameraTick,cpuSlot,entry,
                            MoveName(base,GRead32(base,fighter+280)),enemy.path.x,enemy.path.z);
                }
                if (fighter != kPracticeExtra)
                    GWrite32(base,held,(GRead32(base,held)&~kDirectionButtons) | (retreat ? kWalkLeft : kWalkRight));
                return;
            }
        }
        if (move >= moves + kCombotRun * 112 && move <= moves + kCombotRunLast * 112)
            CallOnFighter(ctx, base, __imp__sub_823165C8, fighter, kCombotApproach);
        if (fighter == kPracticeExtra)
        {
            if (!NativeWalk(base, fighter)) CallOnFighter(ctx, base, __imp__sub_823165C8, fighter, kCombotApproach);
            return;
        }
        // Practice CPU directions are relative to the fighter. This is forward.
        GWrite32(base, held, (GRead32(base, held) & ~kDirectionButtons) | kWalkRight);
    }
    else if (NativeWalk(base, fighter))
    {
        // The extra CPU may take a single stationary tick between
        // two support steps. Keep the leg cycle across that gap without
        // sending a movement input or advancing the collision root.
        if (fighter == kPracticeExtra && !enemy.committed && !enemy.strikePending &&
            g_stage.phase == tekken_force::Phase::Fight && !g_stage.Boss())
        {
            const bool prior = g_cameraTick-enemy.gaitTick == 1;
            const auto move = GRead32(base,fighter+280);
            const auto table = GRead32(base,GRead32(base,fighter+136)+416);
            if (prior && enemy.phase == EnemyPhase::Approach &&
                tekken_force::classic::RetreatClip(move,table)) return;
            if (enemy.phase != EnemyPhase::Windup && !enemy.swing.link && !enemy.followupTick &&
                !GRead8(base,fighter+890) &&
                tekken_force::classic::HoldSideWalk(move,table,g_cpu[cpuSlot].decision,prior)) return;
        }
        CallOnFighter(ctx, base, __imp__sub_823165C8, fighter, kCombotIdle);
    }
}

// Set the pose before the guest publishes its view to the stage and renderer.
PPC_FUNC(sub_82545EE0)
{
    const uint32_t camera = ctx.r3.u32;
    if (InPractice(base) && camera && camera == RenderCamera(base))
    {
        if (!g_camera.ready)
        {
            const uint32_t side = GRead32(base, kPracticeSettings + 100);
            const uint32_t player = ActiveFighter(base, side);
            const uint32_t dummy = ActiveFighter(base, side ^ 1);
            if (player && dummy) PrepareCamera(base, camera, player, dummy);
        }
        if (g_camera.ready) ApplyCameraPose(base, camera);
    }
    __imp__sub_82545EE0(ctx, base);
}

// Several native paths build the render view directly, bypassing sub_82545EE0.
// Apply the same pose to every publication, not just the main camera update.
PPC_FUNC(sub_82541C90)
{
    const bool arena=InPractice(base) && g_camera.ready && ctx.r3.u32 == RenderCamera(base)+16;
    const uint32_t projection=ctx.r4.u32,view=ctx.r5.u32,vp=ctx.r6.u32;
    if (arena)
        ApplyCameraPose(base, ctx.r3.u32 - 16);
    __imp__sub_82541C90(ctx, base);
    if (arena)
    {
        if(TekkenForceStationaryCamera())
        {
            for(unsigned i=0;i<16;++i)
            {
                if(!g_camera.stationaryReady)
                {
                    g_camera.stationaryView[i]=GRead32(base,view+i*4);
                    g_camera.stationaryProjection[i]=GRead32(base,projection+i*4);
                    g_camera.stationaryVp[i]=GRead32(base,vp+i*4);
                }
                GWrite32(base,view+i*4,g_camera.stationaryView[i]);
                GWrite32(base,projection+i*4,g_camera.stationaryProjection[i]);
                GWrite32(base,vp+i*4,g_camera.stationaryVp[i]);
            }
            g_camera.stationaryReady=true;
        }
        TekkenForceTraceCamera("publish",base,RenderCamera(base),PlayerFighter(base),g_cameraTick,
            g_camera.eye.data(),g_camera.target.data());
    }
}

PPC_FUNC(sub_82542D18)
{
    const uint32_t fighter = ctx.r3.u32;
    if (InPractice(base) && g_camera.ready &&
        (fighter == PlayerFighter(base) || IsEnemy(base, fighter)))
    {
        // Animation yaw may rotate through a native string. Keep the command
        // side on the committed basis without overwriting the authored pose.
        const bool committed = fighter == PlayerFighter(base) && g_commit.active &&
            g_commit.life == GRead32(base,fighter+kLife) && !CanWalk(base,fighter);
        const float angle = committed ? g_commit.angle : ReadFloat(base, fighter + 184);
        const float horizontal = std::sin(angle) * g_camera.rightX + std::cos(angle) * g_camera.rightZ;
        const uint32_t side = std::abs(horizontal) < 0.05f ? GRead32(base, fighter + 1024) : horizontal < 0.0f;
        GWrite32(base, fighter + 1020, side);
        GWrite32(base, fighter + 1024, side);
        ctx.r3.u32 = side;
        return;
    }
    __imp__sub_82542D18(ctx, base);
}

void TekkenForceFighterInput(PPCContext& ctx, uint8_t* base)
{
    if (!InPractice(base) || !g_camera.ready) return;
    // These are the fighter input readers. UI navigation and Practice reset
    // read the pad separately and keep their native buttons.
    const uint32_t lr = uint32_t(ctx.lr);
    if (lr != 0x82303A1Cu && lr != 0x823038B4u && lr != 0x82303A70u) return;
    const uint32_t fighter = lr == 0x823038B4u ? ctx.r31.u32 : ctx.r26.u32;
    if (!fighter || fighter != PlayerFighter(base)) return;
    if (lr==0x82303A1Cu) SamplePlayerControls(base);
    if (g_stage.Finished() || Defeated(base, fighter))
    {
        ctx.r3.u32 = 0;
        return;
    }
    if (g_fullRoster) ctx.r3.u32 &= ~kTagButton;
    if (lr != 0x82303A1Cu || !CanWalk(base, fighter)) return;
    if (!(ctx.r3.u32 & kAttackButtons) || g_commit.active) return;
    // Commit the already published selection. A pose callback or a queued RB
    // cycle cannot author a second turn between input and native startup.
    if (g_controls.freeMovement)
    {
        int x,z;
        TekkenForceReadMoveAxes(x,z);
        FaceDirection(base,fighter,x*g_camera.rightX-z*g_camera.rightZ,
                      x*g_camera.rightZ+z*g_camera.rightX);
    }
    else if (g_target && SolidBody(base,g_target))
    {
        if (g_target != kPracticeExtra) GWrite32(base,fighter+kOpponent,g_target);
    }
    g_commit = {true,g_cameraTick,g_controls.freeMovement ? tekken_force::FocusId{} :
        g_focus.selected,ReadFloat(base,fighter+184),GRead32(base,fighter+kLife),
        std::has_single_bit(ctx.r3.u32 & kAttackButtons)};
}

PPC_FUNC(sub_82303BB0)
{
    const uint32_t fighter = ctx.r3.u32;
    __imp__sub_82303BB0(ctx, base);
    if (!InPractice(base) || !g_camera.ready || fighter != PlayerFighter(base) || !CanWalk(base, fighter)) return;
    // Keep command history intact. A depth step uses walk execution.
    // A single held vertical input retains crouch/jump.
    if (GRead32(base, fighter + 2064) & kAttackButtons) return;
    int horizontal, depth;
    TekkenForceReadMoveAxes(horizontal, depth);
    const int movementDepth=g_controls.freeMovement ? depth : g_controls.depthMotion;
    if (NativeDuelLocomotion() && !depth) return;
    if (!g_controls.freeMovement && depth && !movementDepth && !g_controls.nativeVerticalHold)
    {
        GWrite32(base,fighter+2048,horizontal ?
            (1u<<(((horizontal>0)==(GRead32(base,fighter+1024)==0))?6:4)) : 32u);
        GWrite32(base,fighter+2052,0);
        return;
    }
    if (!horizontal && !movementDepth) return;
    if (!g_controls.freeMovement && g_controls.nativeVerticalHold && !movementDepth) return;
    const bool facingRight = GRead32(base, fighter + 1024) == 0;
    const unsigned direction = !horizontal || (horizontal > 0) == facingRight ? 6 : 4;
    GWrite32(base, fighter + 2048, 1u << direction);
    GWrite32(base, fighter + 2052, 0);
}

// The overlay adds target indicators. The gauges themselves use native HUD sprites.
namespace {
enum class Cover { None, Setup, Loading };
std::atomic<Cover> g_cover{ Cover::None };
float GaugeX(unsigned index)
{
    if (g_stage.Boss()) return 534.f;
    return index == 0 ? 387.f : 681.f;
}

bool ProjectMarker(const std::array<float,3>& marker, float& x, float& y)
{
    const auto& eye = g_camera.eye;
    const auto& target = g_camera.target;
    std::array<float, 3> forward{ target[0] - eye[0], target[1] - eye[1], target[2] - eye[2] };
    const float length = std::sqrt(forward[0]*forward[0] + forward[1]*forward[1] + forward[2]*forward[2]);
    for (float& value : forward) value /= length;
    // Match the published view's up vector, including the Fortress bank.
    const auto& n = g_camera.up;
    std::array<float,3> right{forward[1]*n[2] - forward[2]*n[1],
        forward[2]*n[0] - forward[0]*n[2], forward[0]*n[1] - forward[1]*n[0]};
    const float width = std::hypot(right[0],right[1],right[2]);
    if (width < 0.0001f) return false;
    for (float& value : right) value /= width;
    const std::array<float,3> up{right[1]*forward[2] - right[2]*forward[1],
        right[2]*forward[0] - right[0]*forward[2], right[0]*forward[1] - right[1]*forward[0]};
    const std::array<float,3> delta{marker[0]-eye[0],marker[1]-eye[1],marker[2]-eye[2]};
    const auto dot = [&](const auto& axis) {
        return delta[0]*axis[0]+delta[1]*axis[1]+delta[2]*axis[2];
    };
    const float depth = dot(forward);
    if (depth <= 100.f) return false;
    x = 0.5f + 0.5f * std::bit_cast<float>(g_camera.projection[0]) * dot(right) / depth;
    y = 0.5f - 0.5f * std::bit_cast<float>(g_camera.projection[5]) * dot(up) / depth;
    return x > 0.025f && x < 0.975f && y > 0.13f && y < 0.90f;
}
constexpr float kGaugeY = 672.0f;
}

void TekkenForceBlankScreen(bool on, bool loading)
{
    static const bool keep = [] { const char* e = std::getenv("TTT2_TF_NOBLANK"); return e && *e == '1'; }();
    g_cover.store(!on || keep ? Cover::None : loading ? Cover::Loading : Cover::Setup, std::memory_order_relaxed);
}

bool TekkenForceInBattle(uint8_t* base) { return InPractice(base) && g_camera.ready; }
bool TekkenForcePaused(uint8_t* base) { return (GRead32(base,kPracticeFlags) & 0x40000000u) != 0; }
int TekkenForceArena() { return g_run.arena; }
int TekkenForceChapter() { return g_run.chapter; }
tekken_force::Difficulty TekkenForceDifficulty() { return g_run.difficulty; }

int TekkenForceRestartRun(uint8_t* base)
{
    const auto player = PlayerFighter(base);
    if (!player) return -1;
    g_replayGate = false;
    g_replayPairCursor = -1;
    g_moveProbe = -1;
    g_run.Restart();
    g_continueArmed = false;
    return int(GRead32(base, player + 84));
}

void TekkenForceSetDifficulty(tekken_force::Difficulty level)
{
    g_run.difficulty = level;
}

void TekkenForceReplayChapter(int chapter, bool gate)
{
    if (chapter < 0 || chapter > 4 || (chapter == 4 && g_run.initialProgress != 3)) return;
    g_replayGate = gate && chapter < 4;
    g_replayPairCursor = -1;
    const char* pair = std::getenv("TTT2_TF_QA_RANK_PAIR");
    const char* probe = std::getenv("TTT2_TF_QA_MOVES");
    g_moveProbe = !gate && chapter == 3 && (!pair || *pair == '0' || !*pair) &&
        probe && !std::strcmp(probe,"1") && std::getenv("TTT2_TF_DIAG") ? 0 : -1;
    if (!gate && (chapter == 2 || chapter == 3) && pair &&
        (*pair == '2' || *pair == '3') && !pair[1])
    {
        // Select the first matching simultaneous pair, using the chapter's
        // own entries, models, health and subsequent wait events.
        const auto* events = tekken_force::classic::scripts[chapter];
        for (int i = 0; i + 1 < tekken_force::classic::counts[chapter]; ++i)
        {
            const auto& a = events[i];
            const auto& b = events[i + 1];
            if (a.type == 1 && b.type == 1 && a.x == b.x &&
                a.variant == *pair - '0' && b.variant == a.variant)
            {
                g_replayPairCursor = i;
                break;
            }
        }
    }
    g_run.chapter = chapter;
    g_run.arena = tekken_force::Stage::arenas[chapter];
}

void TekkenForceNewRun(int arena)
{
    g_run = {};
    g_replayGate = false;
    g_replayPairCursor = -1;
    g_moveProbe = -1;
    g_run.arena = arena;
    g_run.initialProgress = g_run.progress = tekken_force::LoadClassicProgress();
    g_continueArmed = false;
}

// Consume a fresh A press only after the stage result tally. Back+A still
// belongs to Practice, including when the player holds it through a reset.
int TekkenForceContinue(uint8_t* base)
{
    if (!InPractice(base) || !g_camera.ready || !g_fullRoster || !g_stage.CanContinue() ||
        (GRead32(base, kPracticeFlags) & 0x40000000u))
    {
        g_continueArmed = false;
        return -1;
    }
    const uint16_t buttons = TekkenForceReadButtons();
    if (!tekken_force::FreshContinue(g_continueArmed,buttons)) return -1;
    const uint32_t player = PlayerFighter(base);
    if (!player || !g_run.Advance(g_stage, GRead32(base, player + kLife))) return -1;
    return int(GRead32(base, player + 84));
}

void TekkenForcePublishOverlay(uint8_t* base)
{
    if (!Enabled()) return;
    static bool published = false;
    std::vector<GpuOverlayRect> rects;
    const bool gameplay = InPractice(base) && g_camera.ready && !TekkenForcePaused(base);
    const auto cover = g_cover.load(std::memory_order_relaxed);
    const int pause = TekkenForcePauseChoice();
    const bool covered = cover != Cover::None || pause >= 0;
    if (covered)
        rects.push_back({ 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f });
    tekken_force::StageHud hud;
    if (cover == Cover::Loading || pause >= 0)
    {
        hud = tekken_force::StageHud::Loading(g_run);
        hud.difficultyChoice = TekkenForceDifficultyChoice();
        hud.pauseChoice = pause;
        hud.difficulty = g_run.difficulty;
    }
    else if (g_fullRoster && gameplay && !covered)
    {
        char name[24]{};
        const uint32_t boss = EnemyPartner(base);
        if (g_stage.Boss() && boss)
        {
            const uint32_t id = GRead32(base, boss + 84);
            const uint32_t address = id < 59 ? GRead32(base, 0x82DD1DE0u + id * 4) : 0;
            for (unsigned i = 0; address && i + 1 < sizeof(name); ++i)
                if (!(name[i] = char(GRead8(base, address + i)))) break;
        }
        hud = tekken_force::StageHud::From(g_stage,StageAlong(base,PlayerFighter(base)),name,
                                           g_run.progress,g_run.saveFailed);
        auto mark = [](auto& marker, float x, float z, float height) {
            marker.live = ProjectMarker({
                g_camera.centerX+(g_stage.origin+x)*g_camera.rightX+z*g_camera.rightZ,
                g_camera.floorY+height,
                g_camera.centerZ+(g_stage.origin+x)*g_camera.rightZ-z*g_camera.rightX},
                marker.x,marker.y);
        };
        if (!g_stage.Finished())
        {
            hud.advanceTick = unsigned(g_cameraTick % 40);
            hud.unlocked = g_stage.phase == tekken_force::Phase::Fight && g_controls.freeMovement;
            const auto enemies = Enemies(base);
            hud.scenery.Begin(g_cameraTick,g_stage.scroll);
            const auto protect = [&](uint32_t actor) {
                if (!actor || !GRead32(base,actor+kOnStage)) return;
                // Even the outside portion of an arriving fighter can be
                // visible. Use the unclipped projection, including the bank.
                float x = std::numeric_limits<float>::quiet_NaN(), y = 0;
                ProjectMarker(CameraTorso(base,actor),x,y);
                hud.scenery.Protect(x,!CanWalk(base,actor));
            };
            protect(PlayerFighter(base));
            for (unsigned i=0; i<enemies.size(); ++i)
                if (g_stage.Active(i)) protect(enemies[i]);
            for (unsigned slot : {0u,3u})
            {
                const unsigned gauge = slot == 3;
                if (hud.ranks[gauge] < 0) continue;
                const uint32_t fighter = enemies[slot];
                if (!fighter || !SolidBody(base,fighter)) continue;
                const auto& body = g_bodyMotion[slot+1];
                const bool fresh = body.fighter == fighter && g_cameraTick-body.visibleTick <= 1;
                const auto center = fresh ? body.lastVisible : FloorPosition(base,fighter);
                auto& foot = hud.feet[gauge];
                foot.live = ProjectMarker({center.x,g_camera.floorY,center.z},foot.x,foot.y);
            }
            for (unsigned i=0;i<g_stage.food.size();++i)
            {
                const auto& food = g_stage.food[i];
                if (food.live) mark(hud.pickups[i],food.x,food.z,220.f);
            }
            if (g_stage.eating) mark(hud.chicken,g_stage.eatX,g_stage.eatZ,1350.f-15.f*g_stage.eating);
        }
    }
    g_markerX = g_markerY = 0;
    if (gameplay && !covered && !g_controls.freeMovement &&
        !g_stage.Finished() && g_target && SolidBody(base,g_target) &&
        !Defeated(base,PlayerFighter(base)) && g_focus.selected.generation)
    {
        const int slot = g_focus.selected.slot;
        if (g_fullRoster) hud.selectedGauge = GaugeX(slot)+8.f;
        const auto& body = g_bodyMotion[slot+1];
        const bool fresh = body.fighter == g_target && g_cameraTick-body.visibleTick <= 1;
        const auto center = fresh ? body.lastVisible : FloorPosition(base,g_target);
        // A raised fist or kick can be the highest hurt volume. Track the
        // fighter's stance instead, lowering the chevron on knockdown.
        const bool down = GRead8(base,g_target+kPosture) >= kFirstDownedPosture;
        const float height = ReadFloat(base,g_target+4) + (down ? 1100.f : 2050.f);
        g_marker.Track(g_cameraTick,g_focus.selected.generation,center.x,height,center.z);
        hud.marked = ProjectMarker({g_marker.x,g_marker.y,g_marker.z},hud.markerX,hud.markerY);
        if (hud.marked) { g_markerX = hud.markerX; g_markerY = hud.markerY; }
    }
    else g_marker = {};
    {
        std::lock_guard lock(tekken_force::hudLock);
        tekken_force::currentHud = std::move(hud);
    }
    if (rects.empty() && !published) return;
    published = !rects.empty();
    GpuSetOverlayRects(rects.data(), unsigned(rects.size()));
}

PPC_FUNC(sub_82331B50)
{
    // Costume indices 0/1 are native guest IDs 98/99. Fix the choice before
    // model resources are requested, including the extra Practice actor.
    const uint32_t slot = ctx.r4.u32, character = ctx.r5.u32;
    if (Enabled() && slot >= 1 && slot <= 4 &&
        (character == kCombotFighter || character == kCombotAlternate ||
         (slot == 4 && character == kPracticeDummyFighter)))
    {
        ctx.r5.u32 = slot >= 3 ? kCombotAlternate : kCombotFighter;
    }
    __imp__sub_82331B50(ctx, base);
}

extern "C" PPC_FUNC(__imp__sub_82434348);
extern "C" PPC_FUNC(__imp__sub_824340E8);
// Override the duplicate-fighter palette choice for Force only.
// The extra Practice actor has its own wardrobe outside this four-slot table.
PPC_FUNC(sub_82434348)
{
    const uint32_t table = ctx.r3.u32, slot = ctx.r4.u32;
    __imp__sub_82434348(ctx, base);
    if (!Enabled() || slot < 1 || slot > 3) return;
    const uint32_t entry = table + slot * 28;
    if (slot != 3 && GRead16(base, entry + 20) != 49) return;
    const uint32_t palette = slot == 3 ? TekkenForceBossCostume() : 0;
    GWrite8(base, entry + 23, palette);
    PPCContext apply = ctx;
    apply.r3.u32 = table;
    apply.r4.u32 = slot;
    apply.r5.u32 = palette;
    __imp__sub_824340E8(apply, base);
}

PPC_FUNC(sub_82715898)
{
    const uint32_t slot = ctx.r3.u32, character = ctx.r4.u32;
    __imp__sub_82715898(ctx, base);
    if (!Enabled() || slot < 1 || slot > 4) return;
    const bool boss = slot == 3 && character < 59 && character != 49;
    if (!boss && character != 49) return;
    // Apply the same native palette to the wardrobe before requesting textures.
    const uint32_t wardrobe = CallOnFighter(ctx, base, __imp__sub_827142C0, slot);
    if (!wardrobe) return;
    const uint32_t first = GRead32(base, wardrobe), end = GRead32(base, wardrobe + 4);
    for (uint32_t item = first; item < end; item += 44)
    {
        PPCContext color = ctx;
        color.r3.u32 = 0x82F320E8u; // TU3's native item and default costume palette table.
        color.r4.u32 = character;
        color.r5.u32 = GRead32(base, item);
        color.r6.u32 = boss ? TekkenForceBossCostume() : unsigned(slot >= 3);
        __imp__sub_8249F158(color, base);
        // Unlisted equipment belongs to neither default costume. Clear it
        // rather than carrying an item over from a stored/Practice outfit.
        if (!boss || color.r3.s32 >= 0)
            GWrite32(base, item + 4, color.r3.s32 >= 0 ? color.r3.u32 : 0);
    }
}

PPC_FUNC(sub_823D4690)
{
    // This is the native draw entry for one of the four roster health gauges.
    if (InPractice(base) && GRead32(base, ctx.r3.u32 + 16) != GRead32(base, kPracticeSettings + 100)) return;
    const uint32_t gauge = ctx.r3.u32;
    if (InPractice(base) && g_camera.ready && g_fullRoster)
    {
        // The native gauge caches its 16.16 maximum before the campaign
        // sets 130 HP. Re-initialize only this gauge on the first draw.
        const auto player = PlayerFighter(base);
        if (player && GRead32(base,gauge+8) == GRead32(base,player+76) &&
            ReadFloat(base,gauge+56) != float(GRead32(base,player+108)))
        {
            PPCContext init = ctx;
            init.r4.u32 = player;
            sub_823D3F30(init,base);
        }
    }
    __imp__sub_823D4690(ctx, base);
    if (!InPractice(base) || !g_camera.ready || !g_fullRoster) return;
    // Reuse the native textures, bevel, gradient and damage fill, scaled by the sprite submission below.
    std::array<uint8_t, 144> saved;
    std::memcpy(saved.data(), base + gauge, saved.size());
    const uint32_t fifth = GRead32(base, kFifthFighterSlot);
    GWrite32(base, kFifthFighterSlot, kPracticeExtra);
    const auto enemies = Enemies(base);
    for (unsigned i = 0; i < enemies.size(); ++i)
    {
        const uint32_t actor = enemies[i];
        if (!actor || !GRead32(base, actor + kOnStage)) continue;
        const uint32_t slot = actor == kPracticeExtra ? 4 : GRead32(base, actor + 76);
        GWrite32(base, gauge + 8, slot);
        const float health = float(GRead32(base, actor + kLife)) / 65536.0f;
        const float maxHealth = std::max(1.0f, float(GRead32(base, actor + 108)) / 65536.0f);
        WriteFloat(base, gauge + 24, std::clamp(health / maxHealth, 0.0f, 1.0f));
        WriteFloat(base, gauge + 32, 0.0f);
        WriteFloat(base, gauge + 48, 0.0f);
        WriteFloat(base, gauge + 56, maxHealth * 65536.f);
        for (const unsigned offset : {60u, 84u, 104u, 120u}) GWrite32(base, gauge + offset, 0);
        g_drawingEnemyGauge = int(i);
        g_gaugeMirrored = (slot & 1) != 0;
        g_firstGaugeSprite = true;
        PPCContext draw = ctx;
        draw.r3.u32 = gauge;
        __imp__sub_823D4690(draw, base);
    }
    g_drawingEnemyGauge = -1;
    GWrite32(base, kFifthFighterSlot, fifth);
    std::memcpy(base + gauge, saved.data(), saved.size());
}

PPC_FUNC(sub_822CBD80)
{
    if (InPractice(base) && g_camera.ready && ctx.r3.u32 == PlayerFighter(base))
    {
        const uint32_t player = ctx.r3.u32, saved = GRead32(base,player+kOpponent);
        const uint32_t bound = PoseOpponent(base);
        GWrite32(base,player+kOpponent,bound);
        ctx.r4.u32 = bound;
        __imp__sub_822CBD80(ctx,base);
        GWrite32(base,player+kOpponent,saved);
        return;
    }
    if (InPractice(base) && g_camera.ready && IsEnemy(base, ctx.r3.u32))
    {
        const uint32_t player = PlayerFighter(base);
        GWrite32(base, ctx.r3.u32 + kOpponent, player);
        ctx.r4.u32 = player;
    }
    __imp__sub_822CBD80(ctx, base);
}

uint16_t TekkenForceFilterPadButtons(uint8_t* base, uint16_t buttons, int16_t x, int16_t y)
{
    if (!InPractice(base) || !g_camera.ready) return buttons;
    buttons &= ~uint16_t(0x0200u);
    if (buttons & 0x0020u) return buttons; // Back + A remains the native reset chord.
    constexpr int deadzone=7849; // XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE, as arena movement uses.
    const bool left=(buttons&4u)||x < -deadzone, right=(buttons&8u)||x > deadzone;
    const bool up=(buttons&1u)||y > deadzone, down=(buttons&2u)||y < -deadzone;
    buttons &= ~uint16_t(0x000Fu);
    if (left != right) buttons |= left ? 4u : 8u;
    if (up != down) buttons |= up ? 1u : 2u;
    return buttons;
}

// Canonicalize one melee pair only while the native capsule test runs. Keep
// radial reach, vertical hit levels, hit frames and native damage unchanged.
// No render pose or actor position escapes the temporary query.
PPC_FUNC(sub_822CB9F0)
{
    const uint32_t attacker=ctx.r3.u32, defender=ctx.r4.u32, output=ctx.r5.u32;
    const uint32_t count=ctx.r6.u32, shapes=ctx.r7.u32;
    if (!EncounterPair(base,attacker,defender) || !shapes || !count || count>4)
    {
        __imp__sub_822CB9F0(ctx,base);
        return;
    }
    // TU3 maps a held advance during wake-up to a damaging roll.
    // Walking alone in Expanded never scored that free body check.
    if (g_fullRoster && !g_stage.Boss() && attacker == PlayerFighter(base) &&
        !(TekkenForceReadButtons() & kAttackButtons) &&
        std::string_view(MoveName(base,GRead32(base,attacker+280))) == "Co_newUkCD2")
    {
        ctx.r3.u64 = 0;
        return;
    }
    // Apply a horizontal bound to validated standing jabs and mids
    // before either contact path. The native query still decides each
    // capsule intersection, height, guard and actual hit response.
    EnemyController* soldier = nullptr;
    if (g_fullRoster && !g_stage.Boss() && defender == PlayerFighter(base) && g_attackOwner >= 0 &&
        Enemies(base)[g_attackOwner] == attacker)
    {
        auto& ai = g_enemies[g_attackOwner];
        if (ai.committed && ai.swing.Matches(GRead32(base,attacker+280),ai.generation,
            GRead32(base,attacker+kLife),GRead8(base,attacker+kPosture)))
        {
            // The linked animation plays and consumes its recovery.
            // Never let a guest capsule hit during a protected miss.
            if (ai.swing.followThrough)
            {
                ctx.r3.u64 = 0;
                return;
            }
            soldier = &ai;
            const auto direction = ai.approachAxis;
            const auto line = [&](float x, float z) {
                return tekken_force::classic::StrikeLine{std::hypot(x,z),
                    x*direction.x+z*direction.z,x*direction.z-z*direction.x};
            };
            const auto* a = FighterBody(attacker);
            const auto* b = FighterBody(defender);
            if (a && b && a->visibleTick == b->visibleTick && g_cameraTick-a->visibleTick <= 1 &&
                a->visibleLife == ai.swing.life && b->visibleLife == GRead32(base,defender+kLife) &&
                GRead8(base,defender+kPosture) < kFirstDownedPosture)
            {
                const auto root = line(ReadFloat(base,defender)-ReadFloat(base,attacker),
                                       ReadFloat(base,defender+8)-ReadFloat(base,attacker+8));
                const auto swept = line(b->lastVisible.x-a->lastVisible.x,b->lastVisible.z-a->lastVisible.z);
                if (std::getenv("TTT2_TF_DIAG"))
                    std::fprintf(stderr,"[tf-capsule] tick=%llu action=%d frame=%u root=%.1f pose=%.1f along=%.1f side=%.1f\n",
                        (unsigned long long)g_cameraTick,ai.swing.action,GRead32(base,attacker+212),
                        root.range,swept.range,root.forward,root.across);
                if (tekken_force::classic::ShortRetreat(ai.swing.action,root.range,swept.range) ||
                    tekken_force::classic::MissedLine(ai.swing.action,root,swept,ai.riseProbe && ai.chain == 1))
                {
                    if (std::getenv("TTT2_TF_DIAG"))
                        std::fprintf(stderr,"[tf-reach] tick=%llu slot=%d action=%d root=%.1f pose=%.1f across=%.1f\n",
                            (unsigned long long)g_cameraTick,g_attackOwner,ai.swing.action,
                            root.range,swept.range,swept.across);
                    ctx.r3.u64 = 0;
                    return;
                }
            }
        }
    }
    if (auto* out = ReachTrace(); out && attacker == PlayerFighter(base))
    {
        std::fprintf(out,"[geometry] %llu %08X native %u %u %u",
            (unsigned long long)g_cameraTick,defender,GRead32(base,attacker+280),
            GRead32(base,attacker+212),count);
        const auto dump = [&](uint32_t addr, unsigned floats) {
            for (unsigned i=0; i<floats; ++i)
                std::fprintf(out," %.3f",ReadFloat(base,addr+4*i));
        };
        dump(attacker,3);
        dump(defender,3);
        dump(shapes,count*6);
        dump(defender+2176,14*6);
        std::fputc('\n',out);
    }
    const auto trace = [&](const char* path) {
        if (soldier) soldier->swing.contact = true;
        const uint32_t player=PlayerFighter(base), enemy=attacker==player?defender:attacker;
        const auto enemies = Enemies(base);
        for (unsigned i=0; i<enemies.size(); ++i)
            if (enemies[i]==enemy) g_enemies[i].contactUntil = g_cameraTick+30;
        if (!std::getenv("TTT2_TF_DIAG")) return;
        const float dx=ReadFloat(base,enemy)-ReadFloat(base,player);
        const float dz=ReadFloat(base,enemy+8)-ReadFloat(base,player+8);
        const float angle=std::atan2(FloorDepth(dx,dz),dx*g_camera.rightX+dz*g_camera.rightZ);
        std::fprintf(stderr,"[tf-contact] %s attacker=%08X defender=%08X angle=%.1f radius=%.1f tick=%llu selected=%08X\n",
            path,attacker,defender,angle*180.0f/std::numbers::pi_v<float>,std::hypot(dx,dz),
            (unsigned long long)g_cameraTick,g_target);
    };
    // Preserve every hit the original 3D query already accepts. The side-view
    // query extends angular coverage and never replaces a valid native hit.
    static const int allowance = [] {
        const char* value = std::getenv("TTT2_TF_SECONDARY_OVERLAP");
        return tekken_force::SecondaryAllowance(value ? value : "");
    }();
    uint32_t primary = 0;
    if (allowance >= 0 && attacker == PlayerFighter(base))
    {
        if (!g_target && SolidBody(base, g_secondary.target)) g_secondary = {};
        primary = g_secondary.Observe(g_target, GRead32(base,attacker+280),
            GRead32(base,attacker+212), GRead32(base,attacker+kLife), g_cameraTick);
    }
    PPCContext native=ctx;
    __imp__sub_822CB9F0(native,base);
    if (native.r3.u32)
    {
        trace("native");
        ctx=native;
        return;
    }
    const float ax=ReadFloat(base,attacker), az=ReadFloat(base,attacker+8);
    const float bx=ReadFloat(base,defender), bz=ReadFloat(base,defender+8);
    const float dx=bx-ax, dz=bz-az, radius=std::hypot(dx,dz);
    if (radius < 1.0f || !std::isfinite(radius))
    {
        __imp__sub_822CB9F0(ctx,base);
        return;
    }
    // Test only player fallback queries with a different primary target. Use
    // the original geometry before the temporary side-view transformation.
    if (primary && primary != defender && SolidBody(base, defender))
    {
        const auto project = [&](uint32_t addr) {
            return tekken_force::ProjectedPoint{
                (ReadFloat(base,addr)-ax)*g_camera.rightX + (ReadFloat(base,addr+8)-az)*g_camera.rightZ,
                ReadFloat(base,addr+4)};
        };
        float gap = std::numeric_limits<float>::infinity();
        for (unsigned i=0; i<count; ++i)
        {
            const auto a = project(shapes+i*24), b = project(shapes+i*24+12);
            for (unsigned j=0; j<14; ++j)
            {
                const uint32_t hurt = defender+2176+j*24;
                gap = std::min(gap, tekken_force::ProjectedGap(a,b,project(hurt),
                    ReadFloat(base,hurt+12),ReadFloat(base,hurt+20)));
            }
        }
        if (std::getenv("TTT2_TF_DIAG"))
            std::fprintf(stderr,"[tf-overlap] tick=%llu defender=%08X selected=%08X gap=%.3f allowance=%d skip=%d retained=%d\n",
                (unsigned long long)g_cameraTick,defender,primary,gap,allowance,int(gap > allowance),int(!g_target));
        if (gap > allowance)
        {
            ctx = native;
            return;
        }
    }
    const auto facing = [&](uint32_t actor) {
        const float angle=ReadFloat(base,actor+184);
        const float dot=std::sin(angle)*g_camera.rightX+std::cos(angle)*g_camera.rightZ;
        return std::abs(dot)<.05f ? (GRead32(base,actor+1024) ? -1.0f:1.0f) : (dot>0.0f?1.0f:-1.0f);
    };
    const float along=dx*g_camera.rightX+dz*g_camera.rightZ;
    const float side=std::abs(along)<1.0f ? facing(attacker) : (along>0.0f?1.0f:-1.0f);
    const float vx=ax+side*radius*g_camera.rightX, vz=az+side*radius*g_camera.rightZ;
    std::array<uint8_t,96> savedAttacks{};
    std::array<uint8_t,336> savedHurt{};
    const uint32_t savedX=GRead32(base,defender), savedZ=GRead32(base,defender+8);
    std::memcpy(savedAttacks.data(),base+shapes,count*24);
    std::memcpy(savedHurt.data(),base+defender+2176,savedHurt.size());
    const auto transform = [&](uint32_t point,uint32_t actor,float ox,float oz,float nx,float nz,float sign) {
        const float angle=ReadFloat(base,actor+184);
        const float fx=std::sin(angle), fz=std::cos(angle);
        const float px=ReadFloat(base,point)-ox, pz=ReadFloat(base,point+8)-oz;
        const float forward=px*fx+pz*fz, across=-px*fz+pz*fx;
        WriteFloat(base,point,nx+sign*(forward*g_camera.rightX-across*g_camera.rightZ));
        WriteFloat(base,point+8,nz+sign*(forward*g_camera.rightZ+across*g_camera.rightX));
    };
    for (unsigned i=0;i<count;++i)
    {
        transform(shapes+i*24,attacker,ax,az,ax,az,facing(attacker));
        transform(shapes+i*24+12,attacker,ax,az,ax,az,facing(attacker));
    }
    // Hurt records are centers plus extents, not two endpoints. Preserve radii.
    // Use a consistent opposing hurt pose in the side-view query. Otherwise a
    // target leaning toward another enemy moves its body out of jab reach.
    for (unsigned i=0;i<14;++i) transform(defender+2176+i*24,defender,bx,bz,vx,vz,-side);
    WriteFloat(base,defender,vx); WriteFloat(base,defender+8,vz);
    __imp__sub_822CB9F0(ctx,base);
    std::memcpy(base+shapes,savedAttacks.data(),count*24);
    std::memcpy(base+defender+2176,savedHurt.data(),savedHurt.size());
    GWrite32(base,defender,savedX); GWrite32(base,defender+8,savedZ);
    if (ctx.r3.u32 && output)
    {
        trace("side");
        const float ux=dx/radius, uz=dz/radius;
        const auto unproject = [&](uint32_t point,bool vector) {
            const float px=ReadFloat(base,point)-(vector?0.0f:ax);
            const float pz=ReadFloat(base,point+8)-(vector?0.0f:az);
            const float forward=side*(px*g_camera.rightX+pz*g_camera.rightZ);
            const float across=side*(-px*g_camera.rightZ+pz*g_camera.rightX);
            WriteFloat(base,point,(vector?0.0f:ax)+forward*ux-across*uz);
            WriteFloat(base,point+8,(vector?0.0f:az)+forward*uz+across*ux);
        };
        unproject(output,false);
        if (!(GRead32(base,attacker+936)&0x1000u)) unproject(output+12,true);
    }
}

PPC_FUNC(sub_82314EA0)
{
    const uint32_t fighter = ctx.r3.u32;
    __imp__sub_82314EA0(ctx, base);
    if (!InPractice(base) || !g_camera.ready) return;
    if (fighter==PlayerFighter(base))
    {
        if (CanWalk(base,fighter) && !(TekkenForceReadButtons()&0xF000u) &&
            (g_controls.freeMovement || !g_controls.nativeVerticalHold) && ctx.r3.u32)
        {
            const char* text = MoveName(base, ctx.r3.u32);
            if (g_controls.running)
            {
                if (tekken_force::ForwardRun(text)) return;
                if (LinearWalkName(text) || std::strstr(text,"sDASH") || std::strcmp(text,"Co_fumuA00")==0)
                {
                    const auto entry=ForwardRunEntry(base,GRead32(base,fighter+136));
                    if (entry) { ctx.r3.u32=entry; return; }
                }
            }
            // Keep the native walk animation and its entry/loop transitions.
            if (LinearWalkName(text)) return;
            // Do not auto-stomp an absent opponent during GO.
            if ((g_stage.phase == tekken_force::Phase::Advance &&
                 (tekken_force::ForwardRun(text) || std::strstr(text, "sDASH") ||
                  std::strcmp(text, "Co_fumuA00") == 0)) ||
                std::strstr(text,"sYOKE") || std::strstr(text,"sJUMP") ||
                std::strstr(text,"sSTEP") || std::strstr(text,"sWALK") ||
                std::strstr(text,"cKAM") || std::strstr(text,"cWALK"))
            {
                int horizontal,depth;
                TekkenForceReadMoveAxes(horizontal,depth);
                if (!g_controls.freeMovement) depth=g_controls.depthMotion;
                const uint32_t moveset=GRead32(base,fighter+136);
                const uint32_t neutral=GRead16(base,moveset+138);
                const uint32_t walk = (horizontal || depth) ? ForwardWalkEntry(base, moveset) : 0;
                ctx.r3.u32 = walk ? walk : GRead32(base,moveset+416) + neutral * 112;
            }
        }
        return;
    }
    if (!IsEnemy(base,fighter)) return;
    if (!LoadedCombot(base, fighter))
    {
        if (!g_fullRoster || !g_stage.Boss() || fighter != EnemyPartner(base) || !ctx.r3.u32) return;
        const auto name = MoveName(base,ctx.r3.u32);
        if (!tekken_force::AutomaticRunAttack(name)) return;
        const auto moveset = GRead32(base,fighter+136);
        if (!moveset) return;
        if (std::getenv("TTT2_TF_DIAG"))
            std::fprintf(stderr,"[tf-run-guard] tick=%llu blocked=%s\n",(unsigned long long)g_cameraTick,name);
        ctx.r3.u32 = GRead32(base,moveset+416) + GRead16(base,moveset+138) * 112;
        return;
    }
    const uint32_t table = GRead32(base, GRead32(base, fighter + 136) + 416);
    // Native running can branch into an automatic tackle/chop without an attack input.
    // Entrance animations must never bypass the arena's exclusive attack turn.
    const uint32_t move = (ctx.r3.u32 - table) / 112;
    if (move == 144 || move == 146 || move == 285 || move == 286)
    {
        const auto enemies = Enemies(base);
        const auto slot = std::find(enemies.begin(), enemies.end(), fighter);
        const bool entering = g_enemies[slot - enemies.begin()].entering;
        ctx.r3.u32 = table + (entering ? kCombotRun : kCombotIdle) * 112;
    }
}

// TU3's Force encounter uses Practice for the fight. Skip only the damage
// panel and the position shortcut renderer, leaving their inputs intact.
extern "C" PPC_FUNC(__imp__sub_823ADEE8);
PPC_FUNC(sub_823ADEE8)
{
    if (ctx.lr == 0x823AE3ACu && InPractice(base) && g_camera.ready) return;
    __imp__sub_823ADEE8(ctx, base);
}

extern "C" PPC_FUNC(__imp__sub_82417D68);
PPC_FUNC(sub_82417D68)
{
    if (ctx.lr == 0x82418280u && InPractice(base) && g_camera.ready) return;
    __imp__sub_82417D68(ctx, base);
}

extern "C" PPC_FUNC(__imp__sub_8237ECB0);
PPC_FUNC(sub_8237ECB0)
{
    // This HUD call formats the profile name. Substitute the fighter string
    // for this draw only. Use the roster ID (+84). The fighting profile
    // (+80) may be shared, and outfit IDs (+88) are not in roster order.
    if (ctx.lr == 0x823D23D0u && InPractice(base) && g_camera.ready)
    {
        const uint32_t player = PlayerFighter(base);
        const uint32_t id = player ? GRead32(base, player + 84) : 59;
        const uint32_t name = id < 59 ? GRead32(base, 0x82DD1DE0u + id * 4) : 0;
        if (name && GRead8(base, name))
        {
            const uint32_t argument = ctx.r1.u32 + 92;
            const uint32_t profile = GRead32(base, argument);
            GWrite32(base, argument, name);
            __imp__sub_8237ECB0(ctx, base);
            GWrite32(base, argument, profile);
            return;
        }
    }
    __imp__sub_8237ECB0(ctx, base);
}

PPC_FUNC(sub_822A8160)
{
    const uint32_t sprite = ctx.r3.u32;
    std::array<uint32_t, 4> saved{};
    constexpr unsigned offsets[] = {0, 4, 32, 36};
    if (g_drawingEnemyGauge >= 0)
    {
        for (unsigned i = 0; i < saved.size(); ++i) saved[i] = GRead32(base, sprite + offsets[i]);
        static const bool diag = std::getenv("TTT2_TF_DIAG") != nullptr;
        static unsigned logged = 0;
        if (diag && logged++ < 16)
            std::fprintf(stderr, "[tf-gauge] enemy=%d mirror=%d x=%.1f y=%.1f w=%.1f h=%.1f sx=%.2f sy=%.2f\n",
                g_drawingEnemyGauge, g_gaugeMirrored, ReadFloat(base,sprite), ReadFloat(base,sprite+4),
                ReadFloat(base,sprite+24), ReadFloat(base,sprite+28),ReadFloat(base,sprite+32),ReadFloat(base,sprite+36));
        if (g_firstGaugeSprite)
        {
            g_firstGaugeSprite = false;
            g_gaugeOriginX = ReadFloat(base, sprite);
            g_gaugeOriginY = ReadFloat(base, sprite + 4);
            g_gaugeWidth = ReadFloat(base, sprite + 24) * ReadFloat(base, sprite + 32);
        }
        const float localX = g_gaugeMirrored ?
            g_gaugeOriginX + g_gaugeWidth - ReadFloat(base, sprite) : ReadFloat(base, sprite) - g_gaugeOriginX;
        WriteFloat(base, sprite, GaugeX(g_drawingEnemyGauge) + localX * 0.48f);
        WriteFloat(base, sprite + 4, kGaugeY + (ReadFloat(base, sprite + 4) - g_gaugeOriginY) * 0.60f);
        WriteFloat(base, sprite + 32, ReadFloat(base, sprite + 32) * (g_gaugeMirrored ? -0.48f : 0.48f));
        WriteFloat(base, sprite + 36, ReadFloat(base, sprite + 36) * 0.60f);
    }
    __imp__sub_822A8160(ctx, base);
    if (g_drawingEnemyGauge >= 0)
        for (unsigned i = 0; i < saved.size(); ++i) GWrite32(base, sprite + offsets[i], saved[i]);
}

PPC_FUNC(sub_823D4D38)
{
    if (InPractice(base))
    {
        const uint32_t cpuSide = OpponentSide(base);
        const bool portrait = ctx.lr == 0x823D56B4u && ctx.r5.u32 == 7 - cpuSide;
        const bool name = ctx.lr == 0x823D6964u && ctx.r5.u32 == 35 + cpuSide;
        const bool cpuLabel = ctx.lr == 0x823D6C64u && ctx.r5.u32 == 39 + cpuSide;
        if (portrait || name || cpuLabel) return;
    }
    __imp__sub_823D4D38(ctx, base);
}

PPC_FUNC(sub_823D53C0)
{
    // The Force clock is drawn by StageHud, independently of Practice.
    if (!InPractice(base)) __imp__sub_823D53C0(ctx, base);
}

PPC_FUNC(sub_823D11B8)
{
    // Only suppress the opponent's under-gauge light from the native two-side
    // decoration pass. Player decoration and the four small gauges remain.
    if (InPractice(base) && ctx.lr == 0x823D512Cu &&
        ctx.r5.u32 == 28 + OpponentSide(base)) return;
    __imp__sub_823D11B8(ctx, base);
}

PPC_FUNC(sub_824C75F8)
{
    const uint32_t slot = ctx.r4.u32, request = ctx.r5.u32;
    __imp__sub_824C75F8(ctx, base);
    // Practice can leave a small number of the reserve's texture jobs
    // permanently pending when the fifth model shares the loading queue.
    // Give native loading priority and expire only persistently missing jobs.
    if (Enabled() && slot == 3)
    {
        static thread_local std::unordered_map<uint32_t, unsigned> pending;
        const uint32_t texture = GRead32(base, request + 4);
        if (ctx.r3.u32) pending.erase(texture);
        else if (++pending[texture] >= 120)
        {
            pending.erase(texture);
            ctx.r3.u32 = 1;
        }
        return;
    }
    if (!Enabled() || slot != 4) return;
    const uint32_t character = GRead32(base, kPracticeExtra + 88);
    if (character != kCombotFighter && character != kCombotAlternate) return;
    // Several textures share these component IDs. Most need another pass
    // while loading. Only retire unresolved Practice requests after retries.
    const uint32_t kind = GRead32(base, request + 44), variant = GRead32(base, request + 48);
    // Some boss wardrobes also strand other requests on the extra Combot
    // (e.g. component 71/72). Give those the full reserve loading window.
    const unsigned limit = (kind == 66 && variant == 0) || (kind == 51 && variant == 52) ? 12 : 120;
    static thread_local std::unordered_map<uint32_t, unsigned> retries;
    const uint32_t texture = GRead32(base, request + 4);
    if (ctx.r3.u32)
    {
        retries.erase(texture);
        return;
    }
    if (++retries[texture] >= limit)
    {
        retries.erase(texture);
        ctx.r3.u32 = 1;
    }
}

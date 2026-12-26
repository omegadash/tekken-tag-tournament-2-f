#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../src/runtime/kernel/classic_reaction.h"
#include <array>
#include <cassert>
#include <limits>

using namespace tekken_force::classic;

namespace {
// Host doubles for the same post-contact and end-of-tick path as the game.
struct PPCContext {};
struct FloorPoint { float x, z; };
struct Body { uint32_t fighter; FloorPoint position; };
struct Prior { uint32_t fighter; float x, z; };
struct Stage { int chapter = 0; bool Boss() const { return chapter == 4; } bool Finished() const { return false; } } g_stage;
constexpr unsigned kMaxEnemies = 4, kLife = 96, kPosture = 875, kFirstDownedPosture = 12;
constexpr uint32_t player = 1024, soldier = 2048;
constexpr std::array<uint32_t,5> ArenaActors(uint8_t*) { return {player, soldier, 0, 0, 0}; }
std::array<uint32_t,4096> memory{};
std::array<Body,5> g_bodyMotion{};
std::array<Prior,5> g_motion{};
uint64_t g_cameraTick;
bool g_fullRoster = true, blocked = false;
uint32_t GRead32(uint8_t*, uint32_t at) { return memory.at(at); }
uint8_t GRead8(uint8_t*, uint32_t at) { return uint8_t(memory.at(at)); }
bool SolidBody(uint8_t*, uint32_t actor) { return memory.at(actor + kLife) != 0; }
const char* MoveName(uint8_t*, uint32_t) { return g_stage.chapter == 4 ? "Bv_kamikaze" : "Fu_lp00"; }
FloorPoint root;
FloorPoint FloorPosition(uint8_t*, uint32_t) { return root; }
FloorPoint ClipBodyTravel(uint8_t*, const Body&, FloorPoint from, FloorPoint to)
{
    return blocked ? from : to;
}
void SetFloorPosition(PPCContext&, uint8_t*, uint32_t, float x, float z) { root = {x,z}; }
#include "../src/runtime/kernel/classic_reaction_hook.inl"

void Begin()
{
    g_cameraTick += 100;
    root = {};
    g_bodyMotion[1] = {soldier, root};
    memory[player + 84] = 7;
    memory[soldier + kLife] = 15 << 16;
    memory[soldier + kPosture] = 3;
    ClassicBeginReaction(nullptr, soldier, player, 0, Contact{4}, 5);
    memory[soldier + kLife] = 10 << 16;
    memory[soldier + kPosture] = 1;
    memory[soldier + 280] = 42;
}

float Step(unsigned frame, float distance)
{
    PPCContext ctx;
    ++g_cameraTick;
    g_motion[1] = {soldier, root.x, root.z};
    root.x -= distance * 0.6f;
    root.z += distance * 0.8f;
    memory[soldier + 212] = frame;
    ClassicApplyReaction(ctx, nullptr, soldier, 1);
    ClassicApplyReaction(ctx, nullptr, soldier, 1); // repeat publication
    return std::hypot(root.x, root.z);
}
} // namespace

int main()
{
    static_assert(StandingJab(295, 0, "Kz_lp00", Contact{8}, 8));
    static_assert(StandingJab(0, 7, "Fu_lp00F", Contact{5, 8, Contact::counter}, 7));
    static_assert(StandingJab(0, 42, "Ju_lp00", Contact{4}, 4));
    static_assert(!StandingJab(0, 42, "Ju_lp00F", Contact{4}, 4));
    static_assert(!StandingJab(0, 7, "Fu_lp00", Contact{4, 8, Contact::guarded}, 1));
    static_assert(!StandingJab(0, 7, "Fu_lp00", Contact{4, 8, Contact::airborne}, 2));
    static_assert(!StandingJab(0, 7, "Fu_lp00", Contact{4}, 0));
    static_assert(!StandingJab(0, 8, "Fu_lp00", Contact{4}, 4));
    static_assert(!StandingJab(296, 0, "He_rp00", Contact{14}, 14));
    static_assert(!StandingJab(295, 0, "Mt_rpk_n", Contact{8}, 8));

    Begin();
    constexpr float native[] = {150, 150, 75, 75, 37.5f, 30, 15, 15};
    constexpr float target[] = {199, 398, 497, 596, 645, 684, 703, 722};
    for (unsigned i = 0; i < 8; ++i)
        assert(std::abs(Step(i + 1, native[i]) - target[i]) < 0.01f);
    assert(root.x < 0 && root.z > 0 && root.x == g_bodyMotion[1].position.x);
    assert(!g_classicRecoil[1].fighter);
    assert(std::abs(Step(9, 0) - 722) < 0.01f);

    Begin();
    blocked = true;
    assert(Step(1, 150) == 150);
    blocked = false;
    assert(Step(2, 150) == 300);
    Begin();
    assert(Step(1, 200) == 200); // TU3 already applied a full impulse
    Begin();
    assert(Step(1, 150) == 199);
    memory[soldier + 280] = 43;
    assert(std::abs(Step(2, 150) - 349) < 0.01f);
    Begin();
    memory[soldier + kPosture] = 14;
    assert(Step(1, 150) == 150);
    Begin();
    memory[soldier + kLife] = 0;
    assert(Step(1, 150) == 150);
    Begin();
    ClassicBeginReaction(nullptr, soldier, player, 0, Contact{4}, 5);
    assert(Step(1, 150) == 150);
    Recoil recoil{100, soldier, 15};
    assert(!recoil.Extra(101, soldier, 15, 42, 1, 150)); // no confirmed HP loss
    recoil = {100, soldier, 15};
    assert(!recoil.Extra(101, soldier, 10, 42, 1, std::numeric_limits<float>::quiet_NaN()));

    // Doctor 3659 in Underground. Verify every horizontal step through
    // landing while leaving TU3's move, posture and fall frames untouched.
    PPCContext ctx;
    g_stage.chapter = 4;
    g_bodyMotion[0] = {player, {}};
    memory[player + kLife] = 130 << 16;
    memory[soldier + 84] = 56;
    ClassicBeginReaction(nullptr, player, soldier, 3659, Contact{25, 2, 0x80440000}, 22);
    assert(!g_classicRecoil[0].fighter); // air hit
    ClassicBeginReaction(nullptr, player, soldier, 3659, Contact{25, 2, 0x80600000}, 22);
    assert(!g_classicRecoil[0].fighter); // counter launch
    ClassicBeginReaction(nullptr, player, soldier, 3650, Contact{25, 2, 0x80400000}, 22);
    assert(!g_classicRecoil[0].fighter); // different CPU command
    ClassicBeginReaction(nullptr, player, soldier, 3659, Contact{25, 2, 0x80400000}, 22);
    assert(g_classicRecoil[0].doctor);
    memory[player + kLife] = 108 << 16;
    memory[player + 280] = 100;
    memory[player + kPosture] = 14;
    root = {};
    constexpr float launch[] = {515, 365, 215, 125};
    for (unsigned frame = 1; frame <= 38; ++frame)
    {
        ++g_cameraTick;
        g_motion[0] = {player, root.x, root.z};
        root.x -= frame <= 4 ? launch[frame - 1] : 65.f;
        memory[player + 212] = frame;
        ClassicApplyReaction(ctx, nullptr, player, 0);
        if (frame == 1) assert(root.x == -189);
        if (frame == 8) assert(root.x == -392);
        assert(memory[player + 212] == frame && memory[player + kPosture] == 14);
    }
    assert(std::abs(root.x + 1668) < 0.01f && !g_classicRecoil[0].fighter);

    for (bool earlyHide : {false, true})
    {
        unsigned elapsed = 0;
        bool onStage = true;
        for (unsigned tick = 1; tick <= 104; ++tick)
        {
            assert(AdvanceDefeat(elapsed, 0, onStage) == (tick == 104));
            if (HideDefeat(elapsed, true) || (earlyHide && tick == 9)) onStage = false;
        }
        assert(!AdvanceDefeat(elapsed, 15 << 16, true) && elapsed == 0);
    }
    static_assert(!HideDefeat(179, false) && HideDefeat(180, false));
}

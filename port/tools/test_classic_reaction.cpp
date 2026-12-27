#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../src/runtime/kernel/classic_reaction.h"
#include <array>
#include <cassert>
#include <limits>
#include <cstdio>
#include <cstdlib>

using namespace tekken_force::classic;

static_assert(DoctorProbe(4,0,1,2617.f) && !DoctorProbe(3,0,1,2617.f));
static_assert(!DoctorProbe(4,1,1,2617.f) && !DoctorProbe(4,0,7,2617.f));
static_assert(!DoctorProbe(4,0,1,1500.f) && !DoctorProbe(4,0,1,3250.f));
static_assert(DoctorStep(18) > 29.f && !DoctorStep(19));

namespace {
// Host doubles for the same post-contact and end-of-tick path as the game.
struct PPCContext {};
void ClassicWalls(float&, float&) {}
struct FloorPoint { float x, z; };
struct Body { uint32_t fighter; FloorPoint position; };
struct Prior { uint32_t fighter; float x, z; };
struct Stage {
    int chapter = 0;
    bool Boss() const { return chapter != 0; }
    bool Finished() const { return false; }
    float scroll=0, origin=0;
    struct Camera { int WallCenter(int, int s) const { return s; } } camera;
    struct Actor { int rank=0; } actors[4];
} g_stage;
struct CameraBasis { bool ready=false; float rightX=1, rightZ=0, centerX=0, centerZ=0; } g_camera;
struct Controller { bool againstIdle=false; } g_enemies[4];
int g_attackOwner = -1;
float FloorDepth(float x, float z) { return z*g_camera.rightX-x*g_camera.rightZ; }
constexpr unsigned kMaxEnemies = 4, kLife = 96, kPosture = 875, kFirstDownedPosture = 12;
constexpr uint32_t player = 1024, soldier = 2048;
constexpr std::array<uint32_t,4> Enemies(uint8_t*) { return {soldier,0,0,0}; }
constexpr std::array<uint32_t,5> ArenaActors(uint8_t*) { return {player, soldier, 0, 0, 0}; }
std::array<uint32_t,4096> memory{};
std::array<Body,5> g_bodyMotion{};
std::array<Prior,5> g_motion{};
uint64_t g_cameraTick;
bool g_fullRoster = true, blocked = false;
uint32_t GRead32(uint8_t*, uint32_t at) { return memory.at(at); }
uint8_t GRead8(uint8_t*, uint32_t at) { return uint8_t(memory.at(at)); }
bool SolidBody(uint8_t*, uint32_t actor) { return memory.at(actor + kLife) != 0; }
bool canWalk = false;
bool CanWalk(uint8_t*, uint32_t) { return canWalk; }
const char* moveName = "Fu_lp00";
const char* MoveName(uint8_t*, uint32_t) { return moveName; }
FloorPoint root;
bool playerVictim = false;
FloorPoint FloorPosition(uint8_t*, uint32_t actor)
{
    return playerVictim && actor == soldier ? FloorPoint{900, 0} : root;
}
FloorPoint ClipBodyTravel(uint8_t*, const Body&, FloorPoint from, FloorPoint to)
{
    return blocked ? from : to;
}
void SetFloorPosition(PPCContext&, uint8_t*, uint32_t, float x, float z) { root = {x,z}; }
static std::array<tekken_force::classic::Recoil, kMaxEnemies + 1> g_classicRecoil;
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

static void TestMeasuredPush()
{
    constexpr Contact mid{14,4,0x90000000u};
    static_assert(ReactionFor(false,3,296,49,"Va_t_srpF",mid,0) == Reaction::GuardMid);
    static_assert(ReactionFor(false,3,296,49,"Va_t_srpF",mid,1) == Reaction::None);
    static_assert(ReactionFor(false,3,296,49,"other",mid,0) == Reaction::None);
    static_assert(ReactionFor(false,3,355,49,"Aa_t_slk00",Contact{12,4,0x80400000},12) == Reaction::LowKick);
    static_assert(ReactionFor(false,3,3812,49,"Lw_4lrk",Contact{15,8,0x80400000},19) == Reaction::RetreatKick);
    const auto check = [](Reaction kind, unsigned posture, float total, float extra = 0.f) {
        Recoil r{100,player,130,0,kind};
        assert(r.Posture() == posture);
        const unsigned life = kind == Reaction::GuardMid ? 130 : 107;
        float distance = 0;
        for (unsigned i=1; i<=r.Duration(); ++i)
        {
            constexpr float mid[] = {300,200,150,100,50,40,20,20};
            constexpr float low[] = {100,100,50,50,25,20,10,10};
            constexpr float launch[] = {350,250,150,100};
            const float step = kind == Reaction::GuardMid ? mid[i-1] :
                kind == Reaction::LowKick ? low[i-1] : (i <= 4 ? launch[i-1] : 50) + extra;
            assert(r.Advance(100+i,player,life,42,i,step));
            distance += r.Distance(i);
        }
        assert(std::abs(distance-total) < .01f);
    };
    check(Reaction::GuardMid,2,358);
    check(Reaction::LowKick,1,793);
    check(Reaction::LaunchKick,14,2606);
    assert(BankSlide::Engages(545,-605,-340));
    assert(!BankSlide::Engages(1400,-605,-340) && !BankSlide::Engages(545,-605,340));
    assert(!BankSlide::Engages(0,0,0) && !BankSlide::Engages(300,605,-340));
    float along=0, depth=0;
    for (unsigned i=1; i<=38; ++i)
    {
        const auto v=BankSlide::Step(i);
        along += v.along;
        depth += v.depth;
        if (i==8) assert(std::abs(std::hypot(along,depth)-728.f)<1.f);
        if (i>32) assert(!v.along && !v.depth);
    }
    assert(std::abs(std::hypot(along,depth)-1485.f)<15.f);
    Recoil poke{100,player,130,0,Reaction::Stationary};
    poke.soldierAction = 353;
    poke.lowDrift = true;
    float drift = 0;
    for (unsigned i=1; i<=25; ++i) {
        assert(poke.Advance(100+i,player,121,42,i,0));
        drift += poke.Distance(i);
        if (i==8) assert(drift==524);
        if (i==15) assert(std::abs(drift-604)<.01f);
    }
    assert(std::abs(drift-709)<.01f && !poke.Distance(26));
    assert(!poke.NativeStep(10,5.f));
    check(Reaction::RetreatKick,14,2632,20);
    Recoil r{100,player,130,0,Reaction::GuardMid};
    assert(!r.Advance(101,player,125,42,1,300));
    r = {100,player,130,0,Reaction::GuardMid};
    assert(!r.Advance(101,player,130,42,1,202));
    r = {100,player,130,0,Reaction::LaunchKick};
    assert(r.Advance(101,player,107,42,1,350));
    assert(!r.Advance(102,player,107,42,2,120));
}

static void TestFallRecovery()
{
    constexpr Contact kick{18,8,0x80400000u}, runner{20,6,0x80400000u};
    static_assert(FallRecovery::Matches(300,"Ak_lk00",kick,23));
    static_assert(FallRecovery::Matches(305,"Co_jpRlk00F",runner,24));
    static_assert(!FallRecovery::Matches(300,"Ak_lk00",kick,0));
    static_assert(!FallRecovery::Matches(305,"Ak_lk00",runner,24));
    static_assert(!FallRecovery::Matches(300,"Ak_lk00",Contact{18,8,0x80600000u},27));
    static_assert(!FallRecovery::Matches(300,"Ak_lk00",Contact{18,8,0x80440000u},18));
    static_assert(!FallRecovery::Matches(300,"Ak_lk00",Contact{18,8,0x90000000u},0));

    // The native rise has attack shapes despite being the same uninterrupted
    // recovery. Retiring that protection never forces an early wake-up.
    constexpr unsigned launch = 0x40000;
    moveName = "Ak_lk00";
    memory[player+kLife] = 130u << 16;
    memory[player+kPosture] = 1;
    ClassicBeginReaction(nullptr,player,soldier,300,kick,23);
    assert(!ClassicProtectFall(nullptr,player));
    memory[player+kLife] = 107u << 16;
    for (unsigned age = 1; age <= 96; ++age)
    {
        ++g_cameraTick;
        canWalk = age >= 91;
        memory[player+280] = launch + 112 * (age <= 40 ? 0 : age <= 43 ? 100 :
                                            age <= 70 ? 101 : age <= 90 ? 102 : 400);
        memory[player+212] = age <= 40 ? age : age <= 90 ? age-40 : age-90;
        memory[player+kPosture] = age <= 40 ? 14 : age <= 43 ? 20 : age <= 70 ? 14 : 1;
        memory[player+890] = age >= 71 && age <= 90 ? 2 : 0;
        assert(ClassicProtectFall(nullptr,player) == (age < 96));
        if (age == 71)
        {
            auto interrupted = g_classicFall;
            assert(!interrupted.Protect(g_cameraTick+1,player,107u<<16,42,1,1,2,false));
            assert(!interrupted.fighter);
        }
    }
    assert(!g_classicFall.fighter);
    for (auto actor : {player,soldier})
    {
        FallRecovery failed{0,player,100};
        assert(!failed.Protect(1,actor,actor == player ? 100 : 77,launch,1,14,0,false));
        assert(!failed.fighter);
    }
    FallRecovery interrupted{0,player,100};
    assert(interrupted.Protect(1,player,77,launch,1,14,0,false));
    assert(!interrupted.Protect(2,player,76,launch,2,14,0,false));
    assert(!interrupted.fighter);
    canWalk = false;
    moveName = "Fu_lp00";
}

int main()
{
    TestMeasuredPush();
    TestFallRecovery();
    static_assert(StandingJab(295, 0, "Kz_lp00", Contact{8}, 8));
    static_assert(StandingJab(0, 7, "Fu_lp00F", Contact{5, 8, Contact::counter}, 7));
    static_assert(StandingJab(0, 42, "Ju_lp00", Contact{4}, 4));
    static_assert(StandingJab(0, 2, "Re_lp00", Contact{5}, 5));
    static_assert(StandingJab(0, 10, "Jl_lp00", Contact{5}, 5));
    static_assert(StandingJab(0, 13, "He_lp00", Contact{5}, 5));
    static_assert(StandingJab(0, 47, "Fl_lp00", Contact{5}, 5));
    static_assert(StandingJab(0, 3, "Kg_lp00", Contact{6}, 6));
    static_assert(StandingJab(0, 9, "Jz_lp00", Contact{6, 8, Contact::counter}, 8));
    static_assert(StandingJab(0, 12, "Bx_lp00", Contact{6}, 6));
    static_assert(StandingJab(0, 33, "Cp_lp00", Contact{6}, 6));
    static_assert(StandingJab(0, 58, "Cp_lp00", Contact{6}, 6));
    static_assert(!StandingJab(0, 12, "Bx_lp00", Contact{7}, 7));
    static_assert(!StandingJab(0, 3, "Jz_lp00", Contact{6}, 6));
    static_assert(!StandingJab(0, 9, "Jz_lprpF", Contact{6}, 6));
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
    assert(!recoil.Advance(101, soldier, 15, 42, 1, 150)); // no confirmed HP loss
    recoil = {100, soldier, 15};
    assert(!recoil.Advance(101, soldier, 10, 42, 1, std::numeric_limits<float>::quiet_NaN()));

    // Only the verified stationary clips can discard incidental motion.
    // Keep outward low-punch travel and larger native impulses intact.
    Recoil offset{};
    offset.kind = Reaction::Stationary;
    offset.soldierAction = 353;
    assert(offset.ImpulseLength(1,45,-45) == 0);
    assert(offset.ImpulseLength(1,46,-46) == 46);
    assert(offset.ImpulseLength(1,45,45) == 45);
    assert(offset.ImpulseLength(2,200,-200) == 0);
    assert(offset.ImpulseLength(2,201,-201) == 201);
    offset.soldierAction = 301;
    assert(offset.ImpulseLength(1,25,0) == 0);
    assert(offset.ImpulseLength(3,25.05f,25) == 0);
    assert(offset.ImpulseLength(3,25.1f,-25) == 25.1f);
    Recoil settled{100,0,103,42,Reaction::Stationary,8};
    settled.soldierAction = 301;
    assert(settled.Settled(109,103,42,9) && settled.Settled(132,103,42,32));
    assert(!settled.Settled(109,102,42,9) && !settled.Settled(109,103,43,9));
    assert(settled.Settled(109,103,42,10) && !settled.Settled(109,103,42,11));
    assert(!settled.Settled(139,103,42,39));
    settled.soldierAction = 353;
    assert(!settled.Settled(109,103,42,9));
    settled.soldierAction = 296;
    assert(settled.Settled(109,103,42,9));
    settled.applied = 7;
    assert(!settled.Settled(109,103,42,9));
    offset.kind = Reaction::Standing;
    assert(offset.ImpulseLength(2,25,0) == 25);

    // Doctor 3659 in Underground. Verify every horizontal step through
    // landing while leaving TU3's move, posture and fall frames untouched.
    PPCContext ctx;
    moveName = "Bv_kamikaze";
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
    assert(g_classicRecoil[0].kind == Reaction::Dive);
    memory[player + kLife] = 108 << 16;
    memory[player + 280] = 100;
    memory[player + kPosture] = 14;
    root = {};
    constexpr float launchTravel[] = {515, 365, 215, 125};
    for (unsigned frame = 1; frame <= 38; ++frame)
    {
        ++g_cameraTick;
        g_motion[0] = {player, root.x, root.z};
        root.x -= frame <= 4 ? launchTravel[frame - 1] : 65.f;
        memory[player + 212] = frame;
        ClassicApplyReaction(ctx, nullptr, player, 0);
        if (frame == 1) assert(root.x == -189);
        if (frame == 8) assert(root.x == -392);
        assert(memory[player + 212] == frame && memory[player + kPosture] == 14);
    }
    assert(std::abs(root.x + 1668) < 0.01f && !g_classicRecoil[0].fighter);

    // Apply exact native recoil samples. Pauses near the end of the kick
    // and palm should keep the impact direction, including the two TU3
    // falls whose roots initially travel toward the attacking boss.
    auto replay = [&](int chapter, int actor, const char* name, int action, int power,
                      unsigned posture, std::initializer_list<float> native,
                      unsigned count, float afterEight, float finish, bool wall = false,
                      uint32_t flags = 0x80400000)
    {
        g_cameraTick += 100;
        playerVictim = true;
        g_stage.chapter = chapter;
        root = {};
        moveName = name;
        memory[player + kLife] = 130 << 16;
        memory[player + 84] = 42;
        memory[player + kPosture] = 3;
        memory[soldier + 84] = actor;
        ClassicBeginReaction(nullptr, player, soldier, action, Contact{power, 8, flags}, power);
        assert(g_classicRecoil[0].fighter == player);
        memory[player + kLife] -= power << 16;
        memory[player + kPosture] = posture;
        for (unsigned i = 0; i < count; ++i)
        {
            ++g_cameraTick;
            g_motion[0] = {player, root.x, root.z};
            if (i < native.size()) root.x += native.begin()[i];
            memory[player + 212] = i + 1;
            blocked = wall && i == 1;
            ClassicApplyReaction(ctx, nullptr, player, 0);
            blocked = false;
            if (i == 7) assert(std::abs(root.x + afterEight) < 0.01f);
            assert(root.z == 0);
        }
        assert(std::abs(root.x + finish) < 0.01f && !g_classicRecoil[0].fighter);
    };
    // Action 301 has a distinct eight-frame recoil only for Aa's clean
    // standing kick. The legacy clip and a counter retain generic travel.
    replay(0, 0, "Aa_rk00F", 301, 16, 1, {25,-25,25,0,25,-25,25,25}, 8, 910, 910);
    replay(0, 0, "Aa_rk00F", 301, 16, 1, {25}, 8, 421, 421, true);
    replay(0, 0, "Aa_rk00F", 301, 16, 1, {0}, 8, 722, 722, false, 0x80600000);
    replay(0, 0, "La_t_srkF", 301, 16, 1, {0,0,0,0,3,0,1,3}, 8, 722, 722);
    replay(0, 0, "Va_t_srpF", 296, 14, 1, {0.5f}, 8, 865, 865);
    replay(0, 0, "Va_t_srpF", 296, 14, 1, {0,-16.7f}, 8, 865, 865);
    replay(0, 0, "Pl_t_slpF", 353, 10, 1, {45,200}, 8, 524, 524);
    replay(0, 0, "Pl_t_slpF", 353, 10, 1, {5.5f}, 8, 524, 524);
    replay(0, 0, "Pl_t_slpF", 353, 10, 1, {11.8f}, 8, 524, 524);
    replay(0, 0, "Pl_t_slpF", 353, 10, 1, {11.8f,151}, 8, 524, 524);
    replay(0, 0, "Pl_t_slpF", 353, 10, 1, {11.8f,-151}, 8, 259, 259);
    replay(0, 0, "La_t_srkF", 301, 16, 1, {0,10,10,10,10,10,10,10}, 8, 722, 722);
    replay(0, 0, "La_t_srkF", 301, 16, 1, {0,10,-10}, 8, 408, 408);
    replay(0, 0, "La_t_srkF", 301, 16, 1, {0}, 8, 199, 199, true);
    replay(0, 0, "Le_rk00_0", 301, 16, 1, {-200,-100,-50,-40,-20}, 8, 722, 722);
    replay(0, 0, "Co_t_slp00", 353, 10, 1, {-200,-200,-100,-30,-20}, 8, 722, 722);
    replay(0, 0, "Va_t_srpF", 296, 14, 1, {-200,-200,-100,-100,-50,-40,-20,-20}, 8, 722, 722);
    replay(4, 56, "Co_t_slp00", 3650, 3, 1, {-200,-200,-100,-30,-20}, 30, 192, 995);
    replay(1, 11, "Km_lk00F", 0, 35, 14, {107,17,15,25,31,36,40,45,48,50,50,30},
           38, 1045.5f, 2526.75f);
    replay(3, 13, "He_Gosyouha", 0, 22, 12, {284,0,9,0,0,0,8,40,20,20,20,20,20,20,20,4},
           40, 1364, 1962);
    replay(3, 13, "He_Gosyouha", 0, 22, 12, {284,420,220,100,80,60,40,40},
           40, 1364, 1962);
    replay(3, 13, "He_Gosyouha", 0, 22, 12, {284,420,220,220,120,100,60,40,20},
           40, 1364, 1962);
    replay(3, 13, "He_Gosyouha", 0, 22, 12, {-420,-420,-220,-220,-120,-100,-60,-40,-20},
           40, 1364, 1962);
    replay(1, 11, "Km_lk00F", 0, 35, 14, {107,-250,-150,-100,-50,-50,-50,-50},
           38, 1045.5f, 2526.75f);
    replay(3, 13, "He_Gosyouha", 0, 22, 12, {284}, 40, 330, 330, true);
    static_assert(ReactionFor(false, 3, 0, 13, "He_Gosyouha", Contact{22, 8, 0x80400000}, 22)
                  == Reaction::None);
    static_assert(ReactionFor(true, 1, 0, 11, "Km_lk00F", Contact{35, 8, 0x80600000}, 35)
                  == Reaction::None);
    static_assert(ReactionFor(true, 3, 0, 13, "He_Gosyouha", Contact{22, 8, 0x80440000}, 22)
                  == Reaction::None);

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

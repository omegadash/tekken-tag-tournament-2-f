#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../src/runtime/kernel/classic_damage.h"
#include "../src/runtime/kernel/classic_boss.h"
#include "../src/runtime/kernel/classic_soldier.h"
#include "../src/runtime/kernel/classic_pressure.h"
#include "../src/runtime/kernel/tekken_force_stage.h"
#include <array>
#include <cassert>
#include <cstdio>
#include <cstdlib>

using tekken_force::classic::Contact;
using tekken_force::classic::FighterPower;
using tekken_force::classic::HitPoints;
static_assert(std::size(tekken_force::classic::hurtPercent) == 14);

namespace {
// Synthetic host calls exercise the exact guest adapter without a running game.
struct Reg { uint32_t u32 = 0; };
struct Call { Reg r3, r4, r5, r20, r24; uint32_t lr = 0; };
struct Camera { bool ready = true; } g_camera;
struct Controller
{
    int classicAttack = 0;
    bool guardedKick = false, palmBlocked = false, palmReset = false;
    unsigned attacks = 0, chain = 0;
    tekken_force::classic::SoldierSwing swing{};
};
int g_attackOwner = -1;
std::array<Controller, 4> g_enemies{};
tekken_force::Stage g_stage;
const char* moveName = "";
const char* MoveName(uint8_t*, uint32_t) { return moveName; }
constexpr unsigned kLife = 96, player = 4096, enemy = 8192, second = 12288;
constexpr uint64_t g_cameraTick = 0;
bool force = true;
unsigned nativeDamage = 0;
std::array<uint32_t, 16384 / 4> words{};
uint32_t GRead32(uint8_t*, uint32_t address) { return words.at(address / 4); }
void GWrite32(uint8_t*, uint32_t address, uint32_t value) { words.at(address / 4) = value; }
bool InPractice(uint8_t*) { return force; }
void ClassicBeginReaction(uint8_t*, uint32_t, uint32_t, int, const Contact&, int) {}
uint32_t PlayerFighter(uint8_t*) { return player; }
std::array<uint32_t, 4> Enemies(uint8_t*) { return {enemy, 0, 0, second}; }
bool IsEnemy(uint8_t*, uint32_t id) { return id == enemy || id == second; }
bool Defeated(uint8_t* base, uint32_t id) { return !GRead32(base, id + kLife); }
bool EncounterPair(uint8_t* base, uint32_t a, uint32_t b)
{
    return force && g_camera.ready && ((a == player && IsEnemy(base, b)) || (b == player && IsEnemy(base, a)));
}
} // namespace

#define PPC_FUNC(name) void name(Call& ctx, uint8_t* base)
#include "../src/runtime/kernel/classic_damage_hook.inl"
extern "C" PPC_FUNC(__imp__sub_822E63E8)
{
    auto at = ctx.r5.u32 + 44;
    GWrite32(base, at, GRead32(base, at) + nativeDamage);
}
extern "C" PPC_FUNC(__imp__sub_824D09B0)
{
    const auto at = ctx.r3.u32 + 4;
    const auto hp = GRead32(base, at);
    GWrite32(base, at, hp > ctx.r4.u32 ? hp - ctx.r4.u32 : 0);
}
#undef PPC_FUNC

static unsigned Strike(uint32_t source, uint32_t target, unsigned raw, unsigned native,
                       uint32_t flags = 0, unsigned index = 0, unsigned region = 0)
{
    uint32_t at = target + 2652 + index * 64;
    GWrite32(nullptr, at + 36, region);
    GWrite32(nullptr, at + 40, raw);
    GWrite32(nullptr, at + 44, 2); // Preserve accumulated damage in the guest record.
    GWrite32(nullptr, at + 60, flags);
    Call ctx{{target}, {source}, {at}, {}, {}, 0};
    nativeDamage = native;
    sub_822E63E8(ctx, nullptr);
    return GRead32(nullptr, at + 44) - 2;
}

int main()
{
    // Neutral LP on the first soldier in Expanded. The second contact
    // interrupted its jab, the third finished it with 1 HP of overkill.
    assert(FighterPower(42, "Fu_lp00", 7) == 7);
    assert(FighterPower(7, "Fu_lp01", 7) == 7);
    assert(FighterPower(7, "Fu_lp00", 7) == 4);
    assert(FighterPower(7, "Fu_lp00F", 7) == 5);
    assert(FighterPower(7, "Fu_lp00F", 0) == 0);
    assert(FighterPower(7, "Fu_lp00F", 9) == 9);
    using namespace tekken_force::classic;
    for (const auto& attack : fighterAttacks)
    {
        assert(attack.power > 0 && attack.power < 0x4000);
        assert(FighterPower(attack.fighter, attack.name, attack.native) == attack.power);
        assert(FighterPower(attack.fighter, attack.name, 0) == 0);
    }
    if (std::size(fighterAttacks) > 3)
    {
        assert(FighterPower(13, "He_rp00", 10) == 12);
        assert(FighterPower(13, "He_lp00", 7) == 5);
        if (FighterPower(42, "Ju_lp00", 7) == 4)
        {
            assert(FighterPower(42, "Ju_mc03st", 5) == 15);
            assert(FighterPower(42, "Ju_mc03st2_2", 21) == 21);
            assert(FighterPower(42, "Ju_lplk", 12) == 7);
            assert(FighterPower(42, "Ju_lp00F", 17) == 17); // changed from high to mid
        }
    }
    assert(FighterPower(56, "Co_t_slp00", 5, 3650) == 3);
    assert(FighterPower(56, "Co_t_slp00", 5) == 5);
    assert(FighterPower(56, "Co_t_slk00B", 10, 336) == 12);
    assert(FighterPower(56, "Co_t_slk00B", 10, 3650) == 10);
    assert(FighterPower(56, "Bv_kamikaze", 25, 3659) == 25);
    using tekken_force::classic::DamageRegion;
    static_assert(DamageRegion(4,98,301,"Aa_rk00F",14,0x80400000,3) == 3);
    static_assert(DamageRegion(4,98,301,"Aa_rk00F",14,0x80400000,2) == 4);
    static_assert(DamageRegion(8,99,353,"Pl_t_slpF",13,0x80400000,4) == 3);
    static_assert(DamageRegion(8,99,353,"Pl_t_slpF",13,0x80400000) == 8);
    static_assert(DamageRegion(8,99,353,"Pl_t_slpF",13,0x80600000,4) == 8);
    static_assert(DamageRegion(8,99,353,"Pl_t_slpF",13,0x90000000,4) == 8);
    static_assert(DamageRegion(8,99,353,"Pl_t_slpF",13,0x80440000,4) == 8);
    static_assert(DamageRegion(8,99,353,"other",13,0x80400000,4) == 8);
    static_assert(DamageRegion(10,98,300,"Ak_lk00",25,0) == 8);
    static_assert(DamageRegion(10,99,300,"Ak_lk00",25,0) == 8);
    static_assert(DamageRegion(10,99,300,"Ak_lk00",25,Contact::counter) == 10);
    static_assert(DamageRegion(10,99,300,"Ak_lk00",25,Contact::airborne) == 10);
    static_assert(DamageRegion(10,99,300,"Ak_lk00",25,Contact::guarded) == 10);
    static_assert(DamageRegion(10,7,300,"Ak_lk00",25,0) == 10);
    static_assert(DamageRegion(4,98,300,"Ak_lk00",25,0) == 4);
    constexpr auto dive = DamageRegion(8,56,3659,"Bv_kamikaze",25,0);
    static_assert(dive == 4 && Contact{25,dive}.Damage(33) == 25);
    static_assert(Contact{25,dive,Contact::counter}.Damage(33) == 30);
    static_assert(DamageRegion(8,56,0,"Bv_kamikaze",25,0) == 8);
    static_assert(DamageRegion(8,56,3659,"Bv_kamikaze",25,Contact::airborne) == 8);
    static_assert(DamageRegion(8,56,3659,"Bv_kamikaze",25,Contact::guarded) == 8);
    static_assert(DamageRegion(8,56,3659,"unrelated",25,0) == 8);
    static_assert(DamageRegion(9,56,3659,"Bv_kamikaze",25,0) == 4);
    static_assert(DamageRegion(9,56,3659,"Bv_kamikaze",25,Contact::counter) == 4);
    static_assert(DamageRegion(9,56,3659,"Bv_kamikaze",25,Contact::guarded) == 9);
    static_assert(DamageRegion(10,56,3659,"Bv_kamikaze",25,0) == 10);
    constexpr uint32_t clean = 0x80400000;
    static_assert(SoldierRegion(9,98,295,"Kz_lp00",7,clean,3,2,true,1,1)==8);
    static_assert(SoldierRegion(9,7,295,"Kz_lp00",7,clean,3,2,true,1,1)==9);
    static_assert(SoldierRegion(8,98,353,"Pl_t_slpF",13,clean,1,0,false,1,1)==3);
    static_assert(SoldierRegion(8,98,353,"Pl_t_slpF",13,clean,3,3,false,5,2)==3);
    static_assert(SoldierRegion(4,98,296,"Va_t_srpF",16,clean,1,0,false,2,2)==8);
    static_assert(SoldierRegion(4,98,296,"Va_t_srpF",16,clean,1,0,false,2,1)==4);
    static_assert(SoldierRegion(12,99,296,"Va_t_srpF",16,clean,3,0,true,1,1)==8);
    static_assert(SoldierRegion(12,99,3808,"Va_t_slk00B",10,clean,3,3,true,1,1)==5);
    static_assert(SoldierRegion(12,99,3808,"Va_t_slk00B",10,clean,3,3,false,1,1)==12);
    for (auto extra : {Contact::guarded, Contact::chip, Contact::counter, Contact::airborne})
        assert(SoldierRegion(8,98,353,"Pl_t_slpF",13,clean|extra,1,0,false,1,1)==8);
    static_assert(DamageRegion(7,99,301,"Aa_rk00F",14,clean) == 3);
    static_assert(DamageRegion(7,98,301,"Aa_rk00F",16,clean) == 7);
    static_assert(DamageRegion(7,7,301,"Aa_rk00F",14,clean) == 7);
    static_assert(DamageRegion(7,98,301,"La_t_srkF",14,clean) == 7);
    static_assert(DamageRegion(4,98,301,"Aa_rk00F",14,clean) == 4);
    for (auto extra : {Contact::guarded, Contact::airborne, Contact::counter, 0x2000u})
        assert(DamageRegion(7,98,301,"Aa_rk00F",14,clean | extra) == 7);
    assert(SoldierPower(353, 13) == 10);
    assert(SoldierPower(3812, 25) == 15);
    assert(SoldierPower(353, 0x4000) == 0x4000);
    assert(FighterPower(42, "Ju_mc01", 15) == 15);
    assert(FighterPower(7, "Ju_lp00", 7) == 7);
    Contact forwardJab{5, 8};
    assert(forwardJab.Damage(9) == 6);
    forwardJab.flags = Contact::counter;
    assert(forwardJab.Damage(9) == 7 && HitPoints(forwardJab.power) * 3 == 150);
    Contact jab{4, 8};
    assert(jab.Damage(9) == 5);
    jab.flags = Contact::counter;
    jab.defendingPower = 8;
    jab.defendingStartup = 8;
    jab.defendingFrame = 6;
    assert(jab.Damage(10) == 6 && HitPoints(jab.power) * 3 == 120);
    Contact rightPunch{tekken_force::classic::SoldierPower(296, 10), 4};
    assert(rightPunch.Damage(13) == 14);
    rightPunch.region = 8;
    assert(rightPunch.Damage(13) == 18);

    // Original integer arithmetic truncates after each individual modifier.
    Contact hit{17, 0};
    assert(hit.Damage(21) == 15);
    hit.region = 11;
    assert(hit.Damage(21) == 23);
    hit.flags = Contact::counter;
    hit.defendingPower = -30;
    hit.defendingFrame = 5;
    hit.defendingStartup = 10;
    assert(hit.Damage(21) == 28); // 23 * 1.2 plus a one-point startup bonus.
    hit.specialCounter = true;
    assert(hit.Damage(21) == 36);
    hit.flags |= Contact::airborne;
    assert(hit.Damage(21) == 28);
    hit.priorAirHit = true;
    assert(hit.Damage(21) == 18);
    hit.flags |= Contact::guarded;
    assert(hit.Damage(1) == 0);
    hit.flags |= Contact::chip;
    assert(hit.Damage(1) == 3);
    assert(hit.Damage(0) == 0);
    hit.region = 14;
    assert(hit.Damage(13) == 13);
    assert(HitPoints(17, 4) == 250 && HitPoints(0, -5) == 0);

    g_stage.Mob(0, 0, 0, 0);
    g_stage.Mob(0, 0, 1, 0);
    const auto life = g_stage.fullLife;
    const auto hpA = g_stage.actors[0].life;
    const auto hpB = g_stage.actors[3].life;
    GWrite32(nullptr, player + kLife, life);
    GWrite32(nullptr, enemy + kLife, hpA);
    GWrite32(nullptr, second + kLife, hpB);
    force = false;
    assert(Strike(player, enemy, 20, 24) == 24 && !g_stage.score);
    force = true;
    assert(Strike(enemy, second, 20, 24) == 24 && !g_stage.score);
    // A soldier can clip the waiting partner. Use the normal Force
    // power without awarding the player contact or fallback points.
    const auto saved = g_stage;
    g_attackOwner = 0;
    g_enemies[0].classicAttack = 300;
    auto& swing = g_enemies[0].swing;
    swing.action = 300;
    swing.move = 1234;
    swing.window = Recovery(300,false);
    GWrite32(nullptr, enemy + 280, 1234);
    assert(Strike(enemy,player,25,33,clean,0,8) == 23 && swing.window.link == 44);
    assert(!Strike(enemy,player,25,0,Contact::guarded,0,8));
    assert(swing.window.link == 50 && swing.window.neutral == 55 && !g_enemies[0].guardedKick);
    g_enemies[0].classicAttack = 296;
    assert(Strike(enemy, second, 20, 24) == 12 && g_stage.actors[3].credited);
    assert(Strike(second, enemy, 20, 24) == 24 && !g_stage.actors[0].credited);
    g_stage.Tick(0,0,life,0,{hpA,0,0,hpB-(12u<<16)});
    assert(!g_stage.score && !g_stage.actors[3].credited);
    g_attackOwner = 3;
    g_enemies[3].classicAttack = 3812;
    assert(!Strike(second,enemy,25,0,Contact::guarded) && !g_enemies[3].guardedKick);
    assert(!g_stage.actors[0].credited);
    assert(Strike(second,enemy,25,35) > 0 && g_stage.actors[0].credited);
    g_stage.Tick(0,0,life,0,{0,0,0,hpB-(12u<<16)});
    assert(!g_stage.score && g_stage.defeated == 1 && g_stage.timeGain);
    g_stage = saved;
    GWrite32(nullptr, enemy + 88, 98);
    moveName = "Aa_rk00F";
    g_attackOwner = 0;
    g_enemies[0].classicAttack = 301;
    assert(Strike(enemy, player, 14, 18, clean, 0, 7) == 14);
    assert(GRead32(nullptr, player + 2652 + 36) == 7); // native hit record is untouched
    assert(Strike(enemy, second, 14, 18, clean, 0, 7) == 19);
    g_stage = saved;
    moveName = "";
    g_attackOwner = -1;
    g_enemies = {};
    assert(Strike(enemy, player, 20, 24) == 18 && !g_stage.score);
    g_enemies[0].classicAttack = 3812;
    assert(!Strike(enemy, player, 25, 0, Contact::guarded) && !g_enemies[0].guardedKick);
    g_attackOwner = 0;
    assert(!Strike(enemy, player, 25, 0, Contact::guarded) && g_enemies[0].guardedKick);
    g_attackOwner = -1;
    g_enemies[0].classicAttack = 296;
    assert(Strike(enemy, player, 20, 24) == 12 && !g_stage.score);
    assert(Strike(enemy, player, 0, 0) == 0 && !g_stage.score);
    g_stage.SetMode(2);
    assert(Strike(enemy, player, 20, 24) == 18 && !g_stage.score);
    g_stage.chapter = 3;
    GWrite32(nullptr, enemy + 84, 13);
    moveName = "He_Gosyouha";
    auto& boss = g_enemies[tekken_force::Stage::bossSlot];
    boss.attacks = 1;
    const auto palm = FighterPower(13,moveName,25);
    assert(Strike(enemy, player, 25, 33, clean, 0, 8) == unsigned(Contact{palm,2}.Damage(33)));
    boss.attacks = 2;
    assert(Strike(enemy, player, 25, 33, clean, 0, 8) == unsigned(Contact{palm,8}.Damage(33)));
    g_stage.chapter = 0;
    moveName = "";
    g_stage.SetMode(0);
    assert(Strike(player, enemy, 20, 24) == 18); // only 15 HP remain
    assert(Strike(player, second, 10, 0, Contact::guarded, 1) == 0);
    g_stage.Tick(0, 0, life, 0, {0, 0, 0, hpB});
    assert(g_stage.score == 300 && g_stage.defeated == 1);
    assert(!g_stage.actors[0].credited && !g_stage.actors[3].credited);
    GWrite32(nullptr, enemy + kLife, 0);
    assert(Strike(player, enemy, 20, 24) == 24 && g_stage.score == 300);

    // Two separate guest callbacks for one throw must award the property once.
    Call ctx{{second + kLife - 4}, {3u << 16}, {}, {3}, {2}, 0x822E7BF0u};
    sub_824D09B0(ctx, nullptr);
    ctx.lr = 0x822E7C14u;
    ctx.r4.u32 = 2u << 16;
    sub_824D09B0(ctx, nullptr);
    const auto remaining = GRead32(nullptr, second + kLife);
    assert(remaining == hpB - (5u << 16));
    g_stage.Tick(0, 0, life, 0, {0, 0, 0, remaining});
    assert(g_stage.score == 400);
    g_stage.Tick(0, 0, life, 0, {0, 0, 0, remaining - (1u << 16)});
    assert(g_stage.score == 410); // unhooked loss still uses the fallback
}

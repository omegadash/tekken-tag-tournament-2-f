// Included once by tekken_force.cpp, alongside the offline health hooks.
extern "C" PPC_FUNC(__imp__sub_822E63E8);
extern "C" PPC_FUNC(__imp__sub_824D09B0);

static int ClassicAction(uint8_t* base, uint32_t actor)
{
    if (actor == PlayerFighter(base) || (g_stage.Boss() && g_stage.chapter != 4)) return 0;
    const auto enemies = Enemies(base);
    for (unsigned i = 0; i < enemies.size(); ++i)
        if (enemies[i] == actor && g_stage.Active(i))
            return g_enemies[i].classicAttack;
    return 0;
}

static int ClassicPower(uint8_t* base, uint32_t actor, int action, int power)
{
    if (actor == PlayerFighter(base) || g_stage.Boss())
        return tekken_force::classic::FighterPower(GRead32(base, actor + 84),
            MoveName(base, GRead32(base, actor + 280)), power, action);
    return tekken_force::classic::SoldierPower(action, power);
}

static void ClassicCredit(uint8_t* base, uint32_t victim, unsigned points)
{
    if (!points) return;
    const auto enemies = Enemies(base);
    for (unsigned i = 0; i < enemies.size(); ++i)
    {
        if (enemies[i] != victim || !g_stage.Active(i) || !g_stage.actors[i].life) continue;
        g_stage.Points(points);
        g_stage.actors[i].credited = true;
        break;
    }
}

// Both hurt-volume walkers publish the matching cylinder at hit+36.
// Let TU3 decide if the hit connects and what reaction it should trigger.
// Replace the incoming damage before 822E7868 totals the two contacts,
// so knockouts, simultaneous hits and recoverable life stay in guest order.
PPC_FUNC(sub_822E63E8)
{
    const uint32_t victim = ctx.r3.u32, source = ctx.r4.u32, hit = ctx.r5.u32;
    const bool pair = EncounterPair(base, victim, source);
    const int partner = 3-g_attackOwner;
    const bool friendly = !pair && (g_attackOwner == 0 || g_attackOwner == 3) &&
        !g_stage.Boss() && g_stage.Active(0) && g_stage.Active(3) && source != victim &&
        EncounterPair(base,PlayerFighter(base),source) && Enemies(base)[g_attackOwner] == source &&
        Enemies(base)[partner] == victim && victim;
    if ((!pair && !friendly) || g_stage.Finished() ||
        (hit != victim + 2652 && hit != victim + 2716) || Defeated(base, victim))
    {
        __imp__sub_822E63E8(ctx, base);
        return;
    }
    const uint32_t prior = GRead32(base, hit + 44);
    __imp__sub_822E63E8(ctx, base);
    const int native = int(GRead32(base, hit + 44) - prior);
    const uint32_t move = GRead32(base, victim + 280);
    const int action = ClassicAction(base, source);
    const int raw = int(GRead32(base, hit + 40));
    const int defendingPower = int(GRead32(base, victim + 444));
    const auto nativeRegion = GRead32(base, hit + 36), flags = GRead32(base, hit + 60);
    // The direct clip is cleared on the way back to idle. Keep the
    // actual block result until the next strike or the decision expires.
    if (!friendly && (action == 3812 || action == 300) && (flags & tekken_force::classic::Contact::guarded) &&
        g_attackOwner >= 0 && Enemies(base)[g_attackOwner] == source)
    {
        auto& enemy = g_enemies[g_attackOwner];
        if (action == 3812) enemy.guardedKick = true;
        else if (enemy.swing.action == action && enemy.swing.move == GRead32(base,source+280))
        {
            auto& window = enemy.swing.window;
            window.link = tekken_force::classic::SoldierGuardLink(action,g_attackOwner != 0,
                window.link,window.neutral);
        }
    }
    const auto advancingChain = !friendly && !g_stage.Boss() && g_stage.chapter == 2 &&
        g_attackOwner == 0 && g_stage.actors[0].rank == 3 && source == Enemies(base)[0] &&
        g_enemies[0].swing.move == GRead32(base,source+280) ? g_enemies[0].chain : 0u;
    const auto mappedRegion = (action == 3659 || action == 300 || (!friendly && action == 301) ||
        (advancingChain && action == 353)) ?
        tekken_force::classic::DamageRegion(
            nativeRegion,GRead32(base,source+(action == 3659 ? 84 : 88)),action,
            MoveName(base,GRead32(base,source+280)),raw,flags,advancingChain) : nativeRegion;
    auto region = mappedRegion;
    if (!friendly && !g_stage.Boss() && victim == PlayerFighter(base) && action &&
        (g_attackOwner == 0 || g_attackOwner == 3) && Enemies(base)[g_attackOwner] == source)
    {
        const auto& turn = g_enemies[g_attackOwner];
        if (turn.swing.action == action && turn.swing.move == GRead32(base,source+280))
            region = tekken_force::classic::SoldierRegion(mappedRegion,GRead32(base,source+88),
                action,MoveName(base,turn.swing.move),raw,flags,g_stage.chapter,
                g_stage.actors[g_attackOwner].rank,g_attackOwner == 3,turn.attacks,turn.chain);
    }
    if (!friendly && source != PlayerFighter(base) && g_stage.Boss())
    {
        auto& boss = g_enemies[tekken_force::Stage::bossSlot];
        const auto fighter = GRead32(base,source+84);
        const std::string_view name = MoveName(base,GRead32(base,source+280));
        if (g_stage.chapter == 3 && fighter == 13 && name == "He_Gosyouha" && raw == 25 &&
            (flags & tekken_force::classic::Contact::guarded)) boss.palmBlocked = true;
        region = tekken_force::classic::GateRegion(mappedRegion,g_stage.chapter,fighter,boss.attacks,
                                                  name,raw,flags,boss.palmReset);
    }
    const tekken_force::classic::Contact contact{
        ClassicPower(base, source, action, raw), region, flags,
        ClassicPower(base, victim, ClassicAction(base, victim), defendingPower),
        int(GRead32(base, victim + 212)),
        move ? int(GRead32(base, move + 100)) : 0,
        GRead32(base, source + 1516) || GRead32(base, victim + 1516),
        GRead32(base, victim + 460) != 0
    };
    const int damage = contact.Damage(native);
    // Friendly damage can remove a soldier, but must not trigger the
    // stage's fallback award for an unaccounted change in enemy life.
    if (friendly && damage > 0) g_stage.actors[partner].credited = true;
    if (!friendly) ClassicBeginReaction(base, victim, source, action, contact, damage);
    if (damage != native) GWrite32(base, hit + 44, prior + uint32_t(damage));
    const bool fromPlayer = source == PlayerFighter(base);
    const unsigned points = fromPlayer ? tekken_force::classic::HitPoints(contact.power) : 0;
    ClassicCredit(base, victim, points);
    if (std::getenv("TTT2_TF_DIAG"))
        std::fprintf(stderr, "[%s] tick=%llu fromPlayer=%d raw=%d region=%u flags=%08X "
                     "rival=%d frame=%d startup=%d special=%d priorAir=%d native=%d classic=%d points=%u "
                     "action=%d sourcePower=%d nativeRegion=%u move=%.48s\n",
                     friendly ? "classic-friendly" : "classic-hit",
                     (unsigned long long)g_cameraTick, int(fromPlayer), contact.power, contact.region,
                     contact.flags, contact.defendingPower, contact.defendingFrame, contact.defendingStartup,
                     int(contact.specialCounter), int(contact.priorAirHit), native, damage, points,
                     action, raw, nativeRegion, MoveName(base, GRead32(base, source + 280)));
}

// 822E75F0 accumulates the property groups returned by 822E60D0 in r20
// and r24. The first life adjustment also includes the contact total (r22).
// Award the combined positive timed component once, before life clamps to 0.
PPC_FUNC(sub_824D09B0)
{
    if (ctx.lr == 0x822E7BF0u && (ctx.r20.u32 || ctx.r24.u32) &&
        InPractice(base) && g_camera.ready && !g_stage.Finished())
    {
        const uint32_t victim = ctx.r3.u32 - (kLife - 4);
        if (IsEnemy(base, victim) && !Defeated(base, victim))
        {
            const int timed = int(ctx.r20.u32 + ctx.r24.u32);
            const unsigned points = tekken_force::classic::HitPoints(0, timed);
            ClassicCredit(base, victim, points);
            if (std::getenv("TTT2_TF_DIAG"))
                std::fprintf(stderr, "[classic-timed] tick=%llu amount=%d points=%u\n",
                             (unsigned long long)g_cameraTick, timed, points);
        }
    }
    __imp__sub_824D09B0(ctx, base);
}

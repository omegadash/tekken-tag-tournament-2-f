// Included by tekken_force.cpp before the damage hook. A multi-target jab
// can have a different native reaction and travel limit on each victim.
static std::array<tekken_force::classic::Recoil, kMaxEnemies + 1> g_classicRecoil;

static void ClassicBeginReaction(uint8_t* base, uint32_t victim, uint32_t source, int action,
                                 const tekken_force::classic::Contact& contact, int damage)
{
    if (!g_fullRoster) return;
    const auto actors = ArenaActors(base);
    for (unsigned i = 0; i < actors.size(); ++i)
    {
        if (actors[i] != victim) continue;
        auto& recoil = g_classicRecoil[i];
        const bool simultaneous = recoil.fighter && recoil.tick == g_cameraTick;
        recoil = {};
        if (simultaneous || GRead8(base, victim + kPosture) >= kFirstDownedPosture) return;
        const auto fighter = GRead32(base, source + 84);
        const std::string_view move = MoveName(base, GRead32(base, source + 280));
        const auto kind = tekken_force::classic::ReactionFor(i == 0 && g_stage.Boss(),
            g_stage.chapter, action, fighter, move, contact, damage);
        if (kind == tekken_force::classic::Reaction::None) return;
        recoil = {g_cameraTick, victim, GRead32(base, victim + kLife), 0, kind};
        recoil.reverseSlide = action == 301 && GRead32(base, victim + 84) == 42;
        if (kind == tekken_force::classic::Reaction::Stationary && contact.flags == 0x80400000)
            recoil.soldierAction = action;
        if (recoil.AwayFromSource())
        {
            // A stationary stagger has no native direction and some falls
            // point toward the boss. Lock the attack axis at impact.
            const auto target = FloorPosition(base, victim);
            const auto origin = FloorPosition(base, source);
            const float dx = target.x - origin.x, dz = target.z - origin.z;
            const auto length = std::hypot(dx, dz);
            if (!(length >= 1.f && std::isfinite(length))) recoil = {};
            else { recoil.axisX = dx / length; recoil.axisZ = dz / length; }
        }
        return;
    }
}

static void ClassicApplyReaction(PPCContext& ctx, uint8_t* base, uint32_t fighter, unsigned i)
{
    auto& recoil = g_classicRecoil[i];
    if (!recoil.fighter || recoil.tick == g_cameraTick) return;
    const auto& prior = g_motion[i];
    auto& body = g_bodyMotion[i];
    if (!g_fullRoster || g_stage.Finished() || prior.fighter != fighter ||
        body.fighter != fighter || !SolidBody(base, fighter) ||
        GRead8(base, fighter + kPosture) != recoil.Posture())
    {
        recoil = {};
        return;
    }
    const auto start = FloorPosition(base, fighter);
    const float x = start.x - prior.x, z = start.z - prior.z;
    const unsigned frame = GRead32(base, fighter + 212);
    float length = std::hypot(x, z);
    // After a stationary first step, Jun's 301 stagger can slide exactly
    // ten units per tick toward the attacker. Ignore just that reversed
    // animation offset. All outward travel still gets a collision sweep.
    if (recoil.kind == tekken_force::classic::Reaction::Stationary &&
        frame > 1 && x * recoil.axisX + z * recoil.axisZ < 0)
    {
        // A clean low poke can also re-centre toward the attacking
        // soldier after frame one creates space (151 on the second step
        // in Badlands). Never allow that offset to undo the recoil.
        const bool low = recoil.soldierAction == 353 && length <= 200.f;
        if (low || (recoil.reverseSlide && std::abs(length - 10.f) < 0.05f)) length = 0;
    }
    if (!recoil.Advance(g_cameraTick, fighter, GRead32(base, fighter + kLife),
                        GRead32(base, fighter + 280), frame, length)) return;
    const bool away = recoil.AwayFromSource();
    if (!away && length > 1.f)
    {
        recoil.axisX = x / length;
        recoil.axisZ = z / length;
    }
    const float step = recoil.Distance(frame);
    if (frame == recoil.Duration()) recoil.fighter = 0;
    const FloorPoint end{prior.x + recoil.axisX * step, prior.z + recoil.axisZ * step};
    // A reversed boss launch must be swept from the position before the
    // guest stepped. Ordinary corrections only extend an accepted step.
    const auto accepted = ClipBodyTravel(base, body,
        away ? FloorPoint{prior.x, prior.z} : start, end);
    SetFloorPosition(ctx, base, fighter, accepted.x, accepted.z);
    body.position = FloorPosition(base, fighter);
    if (std::hypot(body.position.x - end.x, body.position.z - end.z) > 0.1f) recoil = {};
}

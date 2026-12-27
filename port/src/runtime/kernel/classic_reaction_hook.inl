// Included by tekken_force.cpp before the damage hook. A multi-target jab
// can have a different native reaction and travel limit on each victim.
static tekken_force::classic::FallRecovery g_classicFall;

static bool ClassicProtectFall(uint8_t* base, uint32_t player)
{
    if (!g_classicFall.fighter) return false;
    if (!g_fullRoster || !player || g_stage.Finished() || g_stage.Boss())
    {
        g_classicFall = {};
        return false;
    }
    return g_classicFall.Protect(g_cameraTick, player, GRead32(base,player+kLife),
        GRead32(base,player+280), GRead32(base,player+212), GRead8(base,player+kPosture),
        GRead8(base,player+890), CanWalk(base,player));
}

static void ClassicBeginReaction(uint8_t* base, uint32_t victim, uint32_t source, int action,
                                 const tekken_force::classic::Contact& contact, int damage)
{
    if (!g_fullRoster) return;
    const auto actors = ArenaActors(base);
    for (unsigned i = 0; i < actors.size(); ++i)
    {
        if (actors[i] != victim) continue;
        auto& recoil = g_classicRecoil[i];
        const bool simultaneous = (recoil.fighter && recoil.tick == g_cameraTick) ||
            (i == 0 && g_classicFall.fighter && g_classicFall.tick == g_cameraTick);
        if (i == 0) g_classicFall = {};
        recoil = {};
        if (simultaneous || GRead8(base, victim + kPosture) >= kFirstDownedPosture) return;
        const auto fighter = GRead32(base, source + 84);
        const std::string_view move = MoveName(base, GRead32(base, source + 280));
        if (i == 0 && !g_stage.Boss() &&
            tekken_force::classic::FallRecovery::Matches(action,move,contact,damage))
            g_classicFall = {g_cameraTick, victim, GRead32(base,victim+kLife)};
        const auto kind = tekken_force::classic::ReactionFor(i == 0 && g_stage.Boss(),
            g_stage.chapter, action, fighter, move, contact, damage);
        if (kind == tekken_force::classic::Reaction::None) return;
        recoil = {g_cameraTick, victim, GRead32(base, victim + kLife), 0, kind};
        recoil.reverseSlide = action == 301 && GRead32(base, victim + 84) == 42;
        if (kind == tekken_force::classic::Reaction::Stationary && contact.flags == 0x80400000 &&
            (action != 301 || move == "Aa_rk00F"))
            recoil.soldierAction = action;
        if (!i && !g_stage.Boss() && g_camera.ready && g_attackOwner >= 0 &&
            Enemies(base)[g_attackOwner] == source)
        {
            const auto& ai = g_enemies[g_attackOwner];
            recoil.lowDrift = recoil.soldierAction == 353 && !ai.againstIdle &&
                !g_stage.actors[g_attackOwner].rank && (g_stage.chapter == 1 || g_stage.chapter == 3);
            if (kind == tekken_force::classic::Reaction::LaunchKick && g_stage.chapter == 3)
            {
                const auto at = FloorPosition(base,victim), from = FloorPosition(base,source);
                const auto rx = g_camera.rightX, rz = g_camera.rightZ;
                const float along = (at.x-from.x)*rx+(at.z-from.z)*rz;
                const float across = -FloorDepth(at.x-from.x,at.z-from.z);
                const float depth = -FloorDepth(at.x-g_camera.centerX,at.z-g_camera.centerZ);
                const float wall = float(g_stage.camera.WallCenter(3,int(g_stage.scroll)));
                const float alongStage = (at.x-g_camera.centerX)*rx+(at.z-g_camera.centerZ)*rz;
                const float gap = alongStage-g_stage.origin-wall+2445.f+.375f*depth;
                recoil.banked = tekken_force::classic::BankSlide::Engages(gap,along,across);
                if (recoil.banked && std::getenv("TTT2_TF_DIAG"))
                    std::fprintf(stderr,"[tf-bank] tick=%llu gap=%.1f axis=%.1f,%.1f\n",
                                 (unsigned long long)g_cameraTick,gap,along,across);
            }
        }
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
    const float length = recoil.ImpulseLength(frame,std::hypot(x,z),x*recoil.axisX+z*recoil.axisZ);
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
    FloorPoint end{prior.x + recoil.axisX * step, prior.z + recoil.axisZ * step};
    if (recoil.banked)
    {
        const auto v = tekken_force::classic::BankSlide::Step(frame);
        const auto rx = g_camera.rightX, rz = g_camera.rightZ;
        end = {prior.x + v.along*rx + v.depth*rz,prior.z + v.along*rz - v.depth*rx};
        ClassicWalls(end.x,end.z);
    }
    // A reversed boss launch must be swept from the position before the
    // guest stepped. Ordinary corrections only extend an accepted step.
    // A shortened step must also sweep from the accepted starting
    // point. Sweeping backwards from the guest's longer step can
    // report a collision with a body we never reached.
    const auto accepted = ClipBodyTravel(base, body,
        recoil.banked || away || step < length ? FloorPoint{prior.x, prior.z} : start, end);
    SetFloorPosition(ctx, base, fighter, accepted.x, accepted.z);
    body.position = FloorPosition(base, fighter);
    if (std::hypot(body.position.x - end.x, body.position.z - end.z) > 0.1f) recoil = {};
}

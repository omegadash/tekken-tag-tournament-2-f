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
        const bool doctor = i == 0 && g_stage.chapter == 4 && g_stage.Boss() &&
            action == 3659 && fighter == 56 && move == "Bv_kamikaze" &&
            damage > 0 && contact.power == 25 && !contact.priorAirHit && contact.flags == 0x80400000;
        if (doctor || tekken_force::classic::StandingJab(action, fighter, move, contact, damage))
            recoil = {g_cameraTick, victim, GRead32(base, victim + kLife), 0, doctor};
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
        GRead8(base, fighter + kPosture) != (recoil.doctor ? 14 : 1))
    {
        recoil = {};
        return;
    }
    const auto start = FloorPosition(base, fighter);
    const float x = start.x - prior.x, z = start.z - prior.z;
    const float length = std::hypot(x, z);
    const float extra = recoil.Extra(g_cameraTick, fighter, GRead32(base, fighter + kLife),
        GRead32(base, fighter + 280), GRead32(base, fighter + 212), length);
    if (!extra) return;
    const FloorPoint end{start.x + x * extra / length, start.z + z * extra / length};
    const auto accepted = ClipBodyTravel(base, body, start, end);
    SetFloorPosition(ctx, base, fighter, accepted.x, accepted.z);
    body.position = FloorPosition(base, fighter);
    if (std::hypot(body.position.x - end.x, body.position.z - end.z) > 0.1f) recoil = {};
}

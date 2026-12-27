#pragma once
#include "tekken_force_arena.h"
#include "tekken_force_controls.h"

namespace tekken_force {
struct FocusCandidate
{
    unsigned generation = 0; // Zero means unavailable. Generations span arena resets.
    float along = 0, depth = 0;
    bool arriving = false, recent = false;

    float Cost(int horizontal, int vertical, int facing) const
    {
        const float distance = std::hypot(along,depth);
        const float length = std::hypot(float(horizontal),float(vertical));
        const float alignment = length && distance > 1 ?
            (horizontal*along + vertical*depth)/(distance*length) : 0.f;
        return std::max(0.f,distance-650.f) + .45f*std::abs(depth) - 500.f*alignment +
            (along*facing < 0 ? 175.f : 0.f) + (arriving ? 750.f : 0.f) - (recent ? 200.f : 0.f);
    }
};

using Candidates = std::array<FocusCandidate,4>;
struct FocusId
{
    int slot = -1;
    unsigned generation = 0;
    bool Valid(const Candidates& choices) const
    {
        return generation && slot >= 0 && slot < int(choices.size()) && choices[slot].generation == generation;
    }
    bool operator==(const FocusId&) const = default;
};

struct Focus
{
    FocusId selected{};
    bool pinned = false;
    TargetAction pending = TargetAction::None;

    bool OpenLane(const Candidates& choices) const
    {
        if (!selected.Valid(choices) || pinned || pending != TargetAction::None ||
            choices[selected.slot].along < 3000.f) return false;
        for (const auto& c : choices)
            if (c.generation && std::hypot(c.along,c.depth) < 2500.f) return false;
        return true;
    }

    // Manual pins win. Otherwise check for a closer fighter in the original
    // engagement radius once the previous turn has settled.
    unsigned cooldown = 0;
    void AutoTurn(const Candidates& choices, int facing, bool safe, int attacking = -1)
    {
        if (cooldown) --cooldown;
        if (cooldown || !safe || pinned || !selected.Valid(choices) || pending != TargetAction::None) return;
        const auto& old = choices[selected.slot];
        const float d = std::hypot(old.along,old.depth);
        for (int i=0;i<int(choices.size());++i)
        {
            const auto& other = choices[i];
            if (!other.generation || i == selected.slot) continue;
            const float range = std::hypot(other.along,other.depth);
            if (std::min(d,range) >= 2500) continue;
            // A supporting body crossing the depth axis can be closer
            // for one sample without replacing the incoming attacker.
            // Never spend the 120-tick turn delay on that crossing.
            if (i != attacking && !other.recent && d < 2500.f &&
                (std::abs(other.along) < .35f * range ||
                 (selected.slot == attacking && (other.arriving || old.recent)))) continue;
            const bool ahead = old.along*facing < 0 && other.along*facing > 0;
            if (d-range >= 400 || (std::abs(d-range)<400 && ahead))
            {
                selected = {i,other.generation};
                cooldown = 120;
                return;
            }
        }
    }

    // Called once per battle tick. An intentional release belongs to the
    // controls. A temporary lack of candidates must not latch free movement.
    void Decide(const Candidates& choices, TargetAction action, bool free, bool safe,
                int horizontal, int vertical, int facing)
    {
        if (free || action == TargetAction::Release) { *this = {}; return; }
        if (!selected.Valid(choices))
        {
            selected = {};
            pinned = false;
            cooldown = 0; // The prior occupant's cooldown cannot outlive that lock.
        }
        if (action != TargetAction::None) pending = action;
        if (!safe) return;
        const auto request = pending;
        pending = TargetAction::None;
        if (request == TargetAction::Cycle)
        {
            for (int j=1; j<=int(choices.size()); ++j)
            {
                const int i=(selected.slot+j)%int(choices.size());
                if (!choices[i].generation) continue;
                selected = {i,choices[i].generation};
                pinned = true;
                return;
            }
        }
        const bool nearest = request == TargetAction::Nearest;
        // Score only an acquisition. A valid lock belongs to the player,
        // even if another opponent moves closer or strikes from behind.
        if (!nearest && selected.generation) return;
        float best = 1.e9f;
        FocusId next;
        for (int i=0; i<int(choices.size()); ++i)
        {
            const auto& c=choices[i];
            if (!c.generation) continue;
            const float cost = nearest ? std::hypot(c.along,c.depth) : c.Cost(horizontal,vertical,facing);
            if (cost < best) { best = cost; next = {i,c.generation}; }
        }
        if (!next.generation) return;
        selected = next;
        pinned = nearest;
    }
};

// A moving torso may briefly reach an opponent well before the feet.
// Stop closing on contact, but wait for the walk-to-idle transition before
// granting the contact exception. Direct reach needs no extra delay.
struct ApproachContact
{
    unsigned ticks = 0;
    bool Ready(bool inReach, bool touching)
    {
        ticks = touching && !inReach ? std::min(ticks+1, 4u) : 0;
        return inReach || ticks == 4;
    }
};

struct StrikeBasis
{
    unsigned generation = 0;
    float along = 0;
    uint32_t life = 0;
    bool Allows(unsigned occupant, uint32_t hp, bool actionable, float forward,
                float depth, bool bodyContact, float reach) const
    {
        return generation && generation == occupant && life == hp && hp && actionable &&
            forward*along > 0 && StrikeAligned(depth) &&
            (std::hypot(forward,depth) <= reach || bodyContact);
    }
};
}

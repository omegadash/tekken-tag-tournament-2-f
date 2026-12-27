#pragma once
#include <array>
#include <cmath>
#include <iterator>

namespace tekken_force::classic::armor
{
using Row = std::array<float,3>;
using Joint = std::array<Row,4>;
using Limb = std::array<Joint,3>; // shoulder to wrist, or thigh to ankle

struct Profile { float upper, lower; };
inline constexpr Profile profiles[] = {
    {.94f,.96f}, {1.04f,1.10f}, {1.16f,1.06f}, {1.22f,1.18f}
};

// The two mechanical shells have different masses. The Falcon has
// a narrow thigh and high boot, the Hawk carries weight higher up.
// These proportions are presentation choices on the local TU3 rig.
inline constexpr Profile legProfiles[] = {
    {.92f,.90f}, {.98f,1.18f}, {1.18f,1.04f}, {1.24f,1.26f}
};
static_assert(std::size(legProfiles)==std::size(profiles));

inline float Dot(const Row& a, const Row& b)
{
    return a[0]*b[0] + a[1]*b[1] + a[2]*b[2];
}

inline Row Radial(const Row& v, const Row& axis, float factor)
{
    const float parallel = (1.f-factor)*Dot(v,axis)/Dot(axis,axis);
    return {v[0]*factor+axis[0]*parallel, v[1]*factor+axis[1]*parallel,
            v[2]*factor+axis[2]*parallel};
}

// Row-vector skeleton. Expand across the shaft between joint origins.
// Cancel that scale in the next link, including its translation, so the
// hand or foot keeps its original pose through flexion and extension.
inline bool Fit(Limb& arm, unsigned rank, bool leg = false)
{
    if (rank >= std::size(profiles)) return false;
    for (const auto& joint : arm)
        for (unsigned i=0; i<4; ++i)
        {
            const auto d = Dot(joint[i],joint[i]);
            if (!std::isfinite(d) || (i<3 ? (d<.01f || d>100.f) : d>1.e8f)) return false;
        }
    if (Dot(arm[1][3],arm[1][3])<.0001f || Dot(arm[2][3],arm[2][3])<.0001f) return false;
    const auto p = leg ? legProfiles[rank] : profiles[rank];
    for (unsigned link=0; link<2; ++link)
    {
        auto& joint = arm[link];
        auto& child = arm[link+1];
        const auto axis = child[3];
        const auto scale = link ? p.lower : p.upper;
        const auto previous = joint;
        for (unsigned i=0; i<3; ++i)
        {
            Row unit{};
            unit[i] = 1;
            const Row expanded = Radial(unit,axis,scale);
            for (unsigned j=0; j<3; ++j)
                joint[i][j] = expanded[0]*previous[0][j] + expanded[1]*previous[1][j] +
                              expanded[2]*previous[2][j];
            child[i] = Radial(child[i],axis,1.f/scale);
        }
        // The child's offset lies on the invariant axis by construction.
    }
    return true;
}
}

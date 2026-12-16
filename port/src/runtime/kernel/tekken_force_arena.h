#pragma once
#include <algorithm>
#include <array>
#include <cmath>

namespace tekken_force {
// Stay on the central Tulip floor around the native starting positions. The
// side camera does not chase depth, so the fighting band must remain readable.
constexpr float kArenaHalfDepth = 900.0f;
constexpr float kCameraBaseDistance = 4800.0f;
constexpr float kCameraBaseRise = 1800.0f;
constexpr float kCameraAimHeight = 700.0f;
constexpr float kBodyContactDistance = 420.0f;

struct FloorPoint { float x, z; };

// A genuine animation commit can be far from the old root but should
// land near the visible fighter. During idle or a dash, a new origin
// far from both would displace the entire animation a second time.
inline bool RecenteredRoot(FloorPoint root, FloorPoint visible, FloorPoint next, bool idleOrDash)
{
    const float limit = idleOrDash ? 300.0f : 1200.0f;
    return std::hypot(next.x - root.x, next.z - root.z) > limit &&
           std::hypot(next.x - visible.x, next.z - visible.z) > limit;
}

// Native stance transitions can publish a whole animation cycle in one
// update. Bound the visual correction before the ordinary body sweep.
inline FloorPoint PoseStep(FloorPoint from, FloorPoint to)
{
    constexpr float maxStep = 180.0f; // Above a native running stride.
    const float dx = to.x - from.x, dz = to.z - from.z;
    const float distance = std::hypot(dx, dz);
    if (distance <= maxStep) return to;
    return {from.x + dx * maxStep / distance, from.z + dz * maxStep / distance};
}

// Camera-relative offsets from the player. Keep the destination reachable
// even when the player is at the front or back edge of the arena.
inline FloorPoint WaitingOffset(unsigned index, float playerDepth)
{
    constexpr FloorPoint slots[] = {{-2200,-650},{2200,650},{-1100,800},{1100,-800}};
    const auto slot = slots[index];
    return {slot.x, std::clamp(playerDepth + slot.z, -kArenaHalfDepth, kArenaHalfDepth) - playerDepth};
}

constexpr float kStrikeDepthTolerance = 180.0f;
inline bool StrikeAligned(float depth)
{
    return std::abs(depth) <= kStrikeDepthTolerance;
}

inline FloorPoint ApproachOffset(float along, float depth, float gap, bool contact)
{
    // At body contact, slide around the player instead of pushing inward.
    // Retain the current side, including a deterministic choice at zero.
    const float side = along < 0 ? -1.0f : 1.0f;
    if (contact && std::abs(depth) > kStrikeDepthTolerance)
        return {-side * std::abs(depth), std::copysign(std::abs(along), depth)};
    return {along - side * gap, depth};
}
struct BodySphere
{
    FloorPoint offset{};
    float height = 0.0f;
    float radius = 0.0f;
};

// The native upper body and pelvis push spheres carry the pose's lean.
using BodyCore = std::array<BodySphere, 2>;

inline float HorizontalContactRadius(const BodySphere& a, const BodySphere& b)
{
    if (a.radius <= 0.0f || b.radius <= 0.0f) return 0.0f;
    const float reach = a.radius + b.radius;
    const float height = b.height - a.height;
    return std::sqrt(std::max(0.0f, reach * reach - height * height));
}

// Sweep one fighter's root against a stationary body. A fighter already
// touching or overlapping can move out, but cannot move deeper through it.
inline float BodyTravelFraction(FloorPoint start, FloorPoint end, FloorPoint body,
                                float radius = kBodyContactDistance)
{
    const double dx = double(end.x) - start.x, dz = double(end.z) - start.z;
    const double x = double(start.x) - body.x, z = double(start.z) - body.z;
    const double toward = x * dx + z * dz;
    if (toward >= 0.0) return 1.0f;
    const double clearance = x * x + z * z - double(radius) * radius;
    if (clearance <= 0.0) return 0.0f;
    const double lengthSquared = dx * dx + dz * dz;
    const double discriminant = toward * toward - lengthSquared * clearance;
    if (discriminant <= 0.0) return 1.0f;
    return float(std::min(1.0, clearance / (-toward + std::sqrt(discriminant))));
}

inline float BodyTravelFraction(FloorPoint start, FloorPoint end, const BodyCore& moving,
                                FloorPoint obstacle, const BodyCore& resting)
{
    float travel = BodyTravelFraction(start, end, obstacle);
    for (const auto& a : moving)
        for (const auto& b : resting)
        {
            const float radius = HorizontalContactRadius(a, b);
            if (radius <= 0.0f) continue;
            // Match the separate sphere centers without changing the root path.
            const FloorPoint center{obstacle.x + b.offset.x - a.offset.x,
                                    obstacle.z + b.offset.z - a.offset.z};
            travel = std::min(travel, BodyTravelFraction(start, end, center, radius));
        }
    return travel;
}

// Distance needed to separate existing contact along a chosen unit direction
// from the first fighter towards the second, including purely pose-driven overlap.
inline float BodySeparation(FloorPoint first, const BodyCore& a, FloorPoint second,
                            const BodyCore& b, FloorPoint direction)
{
    const auto separation = [direction](float x, float z, float radius) {
        const float overlap = radius * radius - x * x - z * z;
        if (overlap <= 0.0f) return 0.0f;
        const float along = x * direction.x + z * direction.z;
        return std::sqrt(along * along + overlap) - along;
    };
    const float dx = second.x - first.x, dz = second.z - first.z;
    float distance = separation(dx, dz, kBodyContactDistance);
    for (const auto& one : a)
        for (const auto& two : b)
            distance = std::max(distance,
                separation(dx + two.offset.x - one.offset.x, dz + two.offset.z - one.offset.z,
                           HorizontalContactRadius(one, two)));
    return distance;
}

constexpr float kPoseLimit = 120.0f;

// Resolve a residual pose overlap after the native model sweep. Try the
// shortest route first, then slide diagonally if the crowd blocks it.
template<class Clip>
inline FloorPoint ClearEnemyPose(FloorPoint player, const BodyCore& playerCore,
                                 FloorPoint enemy, const BodyCore& enemyCore, Clip clip)
{
    const float dx = enemy.x - player.x, dz = enemy.z - player.z;
    const float length = std::hypot(dx, dz);
    if (length < 1.0f) return enemy;
    const FloorPoint away{dx / length, dz / length};
    const auto remaining = [&](FloorPoint p) {
        return BodySeparation(player, playerCore, p, enemyCore, away);
    };
    float best = remaining(enemy);
    FloorPoint result = enemy;
    const auto attempt = [&](FloorPoint dir) {
        if (best < 1.0f) return;
        const float distance = std::min(kPoseLimit, BodySeparation(player, playerCore, enemy, enemyCore, dir));
        const auto point = clip(FloorPoint{enemy.x + dir.x * distance, enemy.z + dir.z * distance});
        const float left = remaining(point);
        if (left < best)
        {
            best = left;
            result = point;
        }
    };
    attempt(away);
    constexpr float diagonal = 0.70710678f;
    attempt({(away.x - away.z) * diagonal, (away.z + away.x) * diagonal});
    attempt({(away.x + away.z) * diagonal, (away.z - away.x) * diagonal});

    // Clamping a diagonal at the arena edge can shorten its useful travel.
    // Solve along the actual slide from the same origin, keeping the cap.
    if (best >= 1.0f)
    {
        const float x = result.x - enemy.x, z = result.z - enemy.z;
        const float moved = std::hypot(x, z);
        if (moved > 0.01f && moved < kPoseLimit) attempt({x / moved, z / moved});
        // A packed group can leave only a sideways route open.
        attempt({-away.z, away.x});
        attempt({away.z, -away.x});
    }
    return result;
}


// If a guard lean pins one enemy against another, try translating the
// contacting models together. Only commit a complete, unobstructed move.
// Index zero is the player and never moves in this pass.
template<size_t N, class Bodies, class Clamp>
bool SlideCrowd(std::array<FloorPoint, N>& points, const std::array<FloorPoint, N>& starts,
                const Bodies& bodies, const std::array<bool, N>& active, size_t index,
                FloorPoint to, Clamp clamp)
{
    std::array<bool, N> moving{};
    moving[index] = true;
    const FloorPoint delta{to.x - points[index].x, to.z - points[index].z};
    auto next = points;
    bool added;
    do
    {
        added = false;
        for (size_t i = 1; i < N; ++i)
        {
            if (!moving[i]) continue;
            const FloorPoint target{points[i].x + delta.x, points[i].z + delta.z};
            const auto bounded = clamp(target);
            if (std::hypot(target.x - bounded.x, target.z - bounded.z) > 0.01f ||
                std::hypot(target.x - starts[i].x, target.z - starts[i].z) > kPoseLimit + 0.01f ||
                BodyTravelFraction(points[i], target, bodies[i].core, points[0], bodies[0].core) < 1.0f)
                return false;
            next[i] = target;
            for (size_t j = 1; j < N; ++j)
                if (active[j] && !moving[j] &&
                    BodyTravelFraction(points[i], target, bodies[i].core, points[j], bodies[j].core) < 1.0f)
                {
                    moving[j] = true;
                    added = true;
                }
        }
    } while (added);
    points = next;
    return true;
}
inline void ClampArenaDepth(float& x,float& z,float centerX,float centerZ,float rightX,float rightZ)
{
    const float depth=-(x-centerX)*rightZ+(z-centerZ)*rightX;
    const float excess=depth-std::clamp(depth,-kArenaHalfDepth,kArenaHalfDepth);
    x+=rightZ*excess;
    z-=rightX*excess;
}
}

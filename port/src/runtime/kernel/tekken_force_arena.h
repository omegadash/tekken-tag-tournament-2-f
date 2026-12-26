#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <string_view>

namespace tekken_force {
// Stay on the central Tulip floor around the native starting positions. The
// side camera does not chase depth, so the fighting band must remain readable.
constexpr float kArenaHalfDepth = 2300.0f;
constexpr float kCameraBaseDistance = 4800.0f;
constexpr float kCameraBaseRise = 1800.0f;
constexpr float kCameraAimHeight = 610.0f;
constexpr float kBodyContactDistance = 420.0f;

struct FloorPoint { float x, z; };

// Guard reactions and buffered continuations can outlive the input
// commitment. Only reuse the accepted floor in the standing move state.
// Chords and paired throw posture (12) retain native placement.
inline bool StandingMoveFloor(bool directedFight, bool committed, unsigned posture,
                              bool moving, bool canWalk, bool dash = false)
{
    // A dash can start in posture 2 one tick before a KO relock.
    return directedFight && !committed && ((dash && (posture == 1 || posture == 2)) ||
                                          (posture == 1 && moving && !canWalk));
}

// Posture 14 includes wake-up as well as lift and airborne hit reactions.
// The move still identifies a launch after it consumes the last attack shape.
constexpr unsigned kLaunchPosture = 14;

inline bool LaunchFloor(unsigned posture, std::string_view move, bool following = false)
{
    if (posture == kLaunchPosture &&
        (move.starts_with("sDw_UP_") || move.starts_with("sDw_AIR") ||
         move == "aDw_vertical" || move.starts_with("Tco_dwup"))) return true;
    // Keep the same floor on landing and during the rise only in a
    // continuous launch sequence. Other knockdowns use native placement.
    // A grounded follow-up can interrupt dwKAM before the rise.
    if (following && posture == kLaunchPosture && move == "dDw_OUC00_") return true;
    return following && (move.starts_with("dwDWN_") || move.starts_with("dwKAM_") ||
           move.starts_with("cOKI_") || move.starts_with("Tco_dwup") ||
           move.starts_with("Co_UToki") || move.starts_with("Co_UokiCr") ||
           move.starts_with("Co_UokiSt") || move == "sOKI_00" ||
           move == "sOKI_L0" || move == "sOKI_R0");
}

// A genuine animation commit can be far from the old root but should
// land near the visible fighter. During idle or a dash, a new origin
// far from both would displace the entire animation a second time.
inline bool RecenteredRoot(FloorPoint root, FloorPoint visible, FloorPoint next, bool idleOrDash)
{
    const float limit = idleOrDash ? 300.0f : 1200.0f;
    return std::hypot(next.x - root.x, next.z - root.z) > limit &&
           std::hypot(next.x - visible.x, next.z - visible.z) > limit;
}

// A forward lean at rest can be ahead of the first native walk origin.
// Carry only a short, already displayed lead into a clear pursuit.
inline bool CarryWalkLead(FloorPoint root, FloorPoint visible, FloorPoint right,
                          int input, float targetAlong)
{
    const float dx = visible.x-root.x, dz = visible.z-root.z;
    return input*targetAlong > kBodyContactDistance && std::hypot(dx,dz) <= 120.f &&
           input*(dx*right.x + dz*right.z) > 1.f;
}

// Turning toward a diagonal target may leave a large depth offset at
// walk entry. Carry the forward component alone if depth was what put
// the stance outside the 120 mm lead budget. Reject a full pose reset.
inline FloorPoint WalkEntryPoint(FloorPoint root, FloorPoint visible, FloorPoint right,
                                 int input, float targetAlong)
{
    if (CarryWalkLead(root,visible,right,input,targetAlong)) return visible;
    const float dx = visible.x-root.x, dz = visible.z-root.z;
    const float lead = dx*right.x + dz*right.z;
    if (std::hypot(dx,dz) > 180.f || std::abs(lead) > 120.f ||
        input*targetAlong <= kBodyContactDistance || input*lead <= 1.f) return root;
    return {root.x + lead*right.x, root.z + lead*right.z};
}

// The first offset on return from a turning attack can still point
// along the old facing. Consume that sample without stepping away from
// the target. A retreat, a sidestep or a forward sample stays native.
inline FloorPoint AttackExitStride(FloorPoint delta, FloorPoint right, int input, float targetAlong)
{
    if (input*targetAlong > 0.f && input*(delta.x*right.x + delta.z*right.z) < 0.f)
        return {};
    return delta;
}

// A walk can change from the forward to the retreat clip on the
// release tick. The new origin is still part of the previous walk.
// A turn with input, a first step or a hit has its own motion.
inline bool StopWalkStride(bool previousWalk, int input, bool unchangedLife)
{
    return previousWalk && input == 0 && unchangedLife;
}

// A first press after steering can stop an idle lean on this frame.
// Only steering can start the walk cycle or consume its first stride.
inline int IdleDirection(int steering, int horizontal, int depth)
{
    return steering ? steering : (depth ? 0 : horizontal);
}

// A release can arrive between steering and the last animation
// sample. Only cancel the old stride here. A new direction still
// belongs to the next simulation tick.
inline int CommittedWalkIntent(int steering, int horizontal, int depth)
{
    return !horizontal && !depth ? 0 : steering;
}

// Do not unwind an already swept contact lean at the moment of
// release. Keep it bounded to one stride and yield to physical pushes.
inline bool HoldStoppedPose(bool stopped, bool recovering, FloorPoint at, FloorPoint root)
{
    return stopped && recovering && std::hypot(at.x-root.x,at.z-root.z) <= 48.f;
}

// The first walk callback can run in the same tick as a final
// unsteerable stance. A distant root belongs to the next sweep.
inline bool KeepExitPose(bool inMove, bool published, FloorPoint shown, FloorPoint root)
{
    return inMove && published && std::hypot(shown.x-root.x,shown.z-root.z) > 180.f;
}

// When a guard cannot step directly away, try sliding along the
// surface of the next body. Pick the tangent facing away from P1.
inline FloorPoint GuardTangent(FloorPoint guard, FloorPoint blocker, FloorPoint away)
{
    const float dx = guard.x-blocker.x, dz = guard.z-blocker.z;
    const float length = std::hypot(dx,dz);
    if (length<1.f) return {};
    const float side = (dx*away.z-dz*away.x) < 0.f ? -1.f : 1.f;
    return {-dz*side/length,dx*side/length};
}

// The last idle lean and the first walk offset can arrive one tick
// apart. Do not show a short idle step against the held direction.
inline bool AgainstWalk(FloorPoint from, FloorPoint next, FloorPoint right, int input)
{
    const float dx = next.x-from.x, dz = next.z-from.z;
    return input*(dx*right.x+dz*right.z) < 0.f && std::hypot(dx,dz) <= 48.f;
}

// A native dash has no late walk callback. While it takes over from
// a finishing attack, preserve a small lead in the held direction
// until the animation catches up. No lock or new root is required.
inline bool HoldDashLead(FloorPoint from, FloorPoint next, FloorPoint right, int input)
{
    const float dx = from.x-next.x, dz = from.z-next.z;
    return input*(dx*right.x+dz*right.z) > 1.f && std::hypot(dx,dz) <= 120.f;
}

// A knockdown against a third fighter can leave the displayed rise
// ahead of the blocked root. Keep at most one contact width plus a
// stride while walking into that lead. Turning or stopping releases it.
inline bool HoldRiseLead(FloorPoint from, FloorPoint root, FloorPoint right, int input)
{
    const float dx = from.x-root.x, dz = from.z-root.z;
    // A guard can nudge the restored root sideways by a few mm.
    // Even a sub-millimetre reverse component then shows for one tick.
    return input*(dx*right.x+dz*right.z) > .01f &&
           std::hypot(dx,dz) <= kBodyContactDistance + 48.f;
}

// An approaching walker can occupy a get-up pose with its logical
// root even though its displayed body has already yielded. Grant
// clearance only for a nearby grounded exit, never for a recenter.
inline bool BlockedRise(FloorPoint from, FloorPoint pose, FloorPoint accepted)
{
    return std::hypot(pose.x-from.x,pose.z-from.z) <= kBodyContactDistance + 48.f &&
           std::hypot(pose.x-accepted.x,pose.z-accepted.z) > 1.f;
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

// A contact lean can change by a few mm on the first walk frame. During
// pursuit let the next strides take up a small displayed lead. Do not
// advance the root, add a stride, or retain it when turning or backing off.
inline FloorPoint PursuitGoal(FloorPoint root, FloorPoint visible, FloorPoint right,
                              int input, float targetAlong)
{
    if (!CarryWalkLead(root,visible,right,input,targetAlong)) return root;
    const float lead = (visible.x-root.x)*right.x + (visible.z-root.z)*right.z;
    return {root.x+lead*right.x,root.z+lead*right.z};
}

// A finishing lunge or knockdown can leave another actor between the
// displayed pose and the root. Recover in short swept steps.
// Try an oblique path when the direct segment is blocked. Each candidate
// starts at the same pose, so retries cannot accumulate displacement.
template<class Clip>
inline FloorPoint RecoverPose(FloorPoint from, FloorPoint goal, Clip clip, float maxStep = 120.f)
{
    const float dx = goal.x - from.x, dz = goal.z - from.z;
    const float distance = std::hypot(dx,dz);
    if (distance < .01f) return from;
    const float scale = std::min(1.f, maxStep / distance);
    const float x = dx * scale, z = dz * scale;
    auto best = clip(FloorPoint{from.x+x,from.z+z});
    auto remaining = [&](FloorPoint p) { return std::hypot(goal.x-p.x,goal.z-p.z); };
    if (remaining(best) <= distance - std::min(maxStep,distance) + .01f) return best;
    for (FloorPoint turn : {FloorPoint{.7071067f,.7071067f}, FloorPoint{.258819f,.9659258f}})
        for (float side : {-1.f,1.f})
        {
            const auto p = clip(FloorPoint{from.x + x*turn.x - side*z*turn.z,
                                           from.z + z*turn.x + side*x*turn.z});
            if (remaining(p) < remaining(best)) best = p;
        }
    return best;
}

// Native launch velocity falls from 250 to 150 mm over the first two
// samples. Keep that impulse on a clear path. A blocked fall must never
// consume all of the missing translation when the attacker steps away.
template<class Clip>
inline FloorPoint RecoverFall(FloorPoint from, FloorPoint goal, unsigned frame, Clip clip)
{
    return RecoverPose(from,goal,clip,frame == 1 ? 250.f : frame == 2 ? 150.f : 120.f);
}

// Mt_rpk_n and Mt_rpk_y contain both sides of the spin relative to one
// origin. At frame one Miguel is 889 mm behind it. Place his pelvis at
// the grab, then ease the common origin back to his gameplay position.
// The defender leaves his hands at frame 65 and lands at frame 87.
inline FloorPoint MiguelThrowOffset(FloorPoint player, FloorPoint defender, unsigned frame, bool victim)
{
    const float dx = defender.x-player.x, dz = defender.z-player.z;
    const float range = std::hypot(dx,dz);
    if (!frame || frame >= 87 || range < 1.f) return {};
    auto ease = [](float t) { return t*t*(3.f-2.f*t); };
    const float common = 889.f/range * ease(1.f - std::min(frame-1,64u)/64.f);
    const float release = frame <= 65 ? 1.f : ease((87-frame)/22.f);
    const float scale = victim ? common-release : common;
    return {dx*scale,dz*scale};
}

// Sampling the links separately avoids thickening the standing push
// spheres. Each link has both ends and two interior samples. The final
// three joints are the head and the two palms in the shared rig.
struct GripPoint { float x, y, z; };
constexpr unsigned kGripJoints[] = {0,4,74,7,8,9,11,12,13,14,15,16,20,17,18,19,21,81,96};
using GripJoints = std::array<GripPoint,19>;
namespace grip {
using Point = GripPoint;
using Basis = std::array<Point,3>;
inline Point operator+(Point a, Point b) { return {a.x+b.x,a.y+b.y,a.z+b.z}; }
inline Point operator-(Point a, Point b) { return {a.x-b.x,a.y-b.y,a.z-b.z}; }
inline Point operator*(Point a, float s) { return {a.x*s,a.y*s,a.z*s}; }
inline float Dot(Point a, Point b) { return a.x*b.x+a.y*b.y+a.z*b.z; }
inline Point Cross(Point a, Point b) { return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x}; }
inline float Length(Point v) { return std::sqrt(Dot(v,v)); }
inline Point Unit(Point v) { return v * (1.f/std::max(Length(v),.00001f)); }
inline Point Reject(Point v, Point axis) { return v-axis*Dot(v,axis); }

// Shortest rotation between two unit directions. The caller rejects
// collapsed limbs and reaches that would turn the arm inside out.
inline Point Turn(Point v, Point from, Point to)
{
    const auto k = Cross(from,to);
    return v + Cross(k,v) + Cross(k,Cross(k,v))*(1.f/std::max(.001f,1.f+Dot(from,to)));
}

struct Torso { Point hip, chest, head; };
inline Point ToPoint(Point p, Point a, Point b)
{
    const auto v = b-a;
    return p - (a + v*std::clamp(Dot(p-a,v)/std::max(.001f,Dot(v,v)),0.f,1.f));
}

// Keep the palm seated even if the defender has a different build.
inline bool Touching(Point palm, const Torso& body, Point guard, Point elbow)
{
    return Length(ToPoint(palm,body.hip,body.chest)) <= 208.f+73.f ||
           Length(ToPoint(palm,body.chest,body.head)) <= 127.f+73.f ||
           Length(palm-body.head) <= 142.f+73.f ||
           Length(ToPoint(palm,guard,elbow)) <= 88.f+73.f;
}

constexpr float kPalmContact = 14.f;

// Keep the forearm outside the chest, neck and head. In the affected
// poses the closest end of the forearm is the wrist. The replay check
// measures the complete elbow-to-wrist segment after skinning.
inline void ClearTorso(Point& wrist, const Torso& body)
{
    auto clear = [&](Point delta, float radius)
    {
        const float distance = Length(delta);
        const float limit = radius+78.f+5.f;
        if (distance < limit) wrist = wrist + Unit(delta)*(limit-distance);
    };
    clear(ToPoint(wrist,body.hip,body.chest),208.f);
    clear(ToPoint(wrist,body.chest,body.head),127.f);
    clear(wrist-body.head,142.f);
}

// Hinge at the wrist instead of sinking the forearm to keep the palm
// seated. Intersect the hand's reach with each contact sphere, taking
// the smallest turn. Preserve the animated orientation on a firm grip.
inline Point SeatPalm(Point wrist, Point hand, const Torso& body, Point guard, Point elbow)
{
    const auto palm = wrist+hand;
    const float reach = Length(hand);
    if (!(reach>50.f && reach<200.f)) return hand;
    Point result = hand;
    float best = .94f; // Limit the extra wrist bend to about 20 degrees.
    auto consider = [&](Point delta, float radius)
    {
        const float limit = radius+73.f-kPalmContact;
        if (Length(delta)<=limit) return true;
        const auto axis = hand-delta;
        const float range = Length(axis);
        if (!(range>1.f)) return false;
        const auto n = Unit(axis);
        const float along = (range*range+reach*reach-limit*limit)/(2.f*range);
        const auto side = Reject(hand,n);
        if (!(std::abs(along)<reach && Length(side)>1.f)) return false;
        const auto candidate = n*along + Unit(side)*std::sqrt(reach*reach-along*along);
        const float alignment = Dot(candidate,hand)/(reach*reach);
        if (alignment>best)
        {
            best = alignment;
            result = candidate;
        }
        return false;
    };
    if (consider(ToPoint(palm,guard,elbow),88.f) ||
        consider(ToPoint(palm,body.hip,body.chest),208.f) ||
        consider(ToPoint(palm,body.chest,body.head),127.f) ||
        consider(palm-body.head,142.f)) return hand;
    return result;
}

inline bool GripWindow(unsigned frame, bool support)
{
    if (support) return (frame>=15 && frame<=21) || (frame>=44 && frame<=51);
    return frame==1 || frame==2 || (frame>=4 && frame<=39);
}

// The reaching arm crosses the raised guard at entry and the opposite
// shoulder in the spin. The supporting arm only brushes the torso.
inline bool Reach(unsigned frame, bool support, Point shoulder, Point elbow, Point wrist,
                  Point hand, Point guard, Point guardElbow, Point& bend, Point& target, const Torso& body)
{
    if (!GripWindow(frame,support)) return false;
    const float radius = frame == 2 ? 184.f : 172.f;
    const auto offset = wrist-guard;
    target = wrist;
    if (support)
    {
        ClearTorso(target,body);
    }
    else if (frame==4 || frame==5)
    {
        // Bridge the transfer from the guard to the chest. Let the
        // wrist rotation supply the last 18 mm of the reach.
        const auto delta = ToPoint(wrist+hand,body.hip,body.chest);
        const float reach = 208.f+73.f-kPalmContact+18.f;
        target = wrist - Unit(delta)*std::clamp(Length(delta)-reach,0.f,90.f);
    }
    else if (frame == 1)
    {
        if (!(Length(offset)<radius)) return false;
        const auto axis = Unit(guardElbow-guard);
        const auto side = Reject(shoulder-guard,axis);
        if (!(Length(guardElbow-guard)>100.f && Length(side)>100.f)) return false;
        target = guard + Unit(Unit(side)+axis*.13f)*173.f;
    }
    else if (Length(offset)<radius-.05f)
    {
        const auto direction = Unit(shoulder-guard);
        const float along = Dot(offset,direction);
        const float distance = std::sqrt(along*along + radius*radius - Dot(offset,offset))-along;
        if (!(distance > 0.f && distance < 120.f)) return false;
        target = wrist + direction*distance;
    }

    if (!support && (frame==2 || (frame>=4 && frame<=12) || frame>=33))
        ClearTorso(target,body);
    if (!(Length(target-wrist)>.05f && Length(target-wrist)<(frame==1 ? 320.f : 120.f))) return false;

    // Two rigid links. Carry the animated elbow plane along with the
    // new reach and tuck the opening elbow toward the next pose.
    const float a = Length(elbow-shoulder), b = Length(wrist-elbow), c = Length(target-shoulder);
    if (!(a>100.f && b>100.f && c>std::abs(a-b)+1.f && c<a+b-1.f)) return false;
    const auto before = Unit(wrist-shoulder), after = Unit(target-shoulder);
    if (!(Dot(before,after)>0.f)) return false;
    auto pole = Reject(Turn(elbow-shoulder,before,after),after);
    if (!(Length(pole)>1.f)) return false;
    if (frame == 1) pole = pole - Cross(after,pole)*.31f;
    const float along = (a*a-b*b+c*c)/(2.f*c);
    bend = shoulder + after*along + Unit(pole)*std::sqrt(std::max(0.f,a*a-along*along));
    return Dot(Unit(elbow-shoulder),Unit(bend-shoulder)) > 0.f &&
           Dot(Unit(wrist-elbow),Unit(target-bend)) > -.5f;
}

// Row-vector rig, including model scale. Express a world basis in
// its new parent without changing any of the local translations.
inline bool Relative(const Basis& world, const Basis& parent, Basis& local,
                     Point delta = {}, Point* offset = nullptr)
{
    const Basis inverse{Cross(parent[1],parent[2]),Cross(parent[2],parent[0]),Cross(parent[0],parent[1])};
    const float det = Dot(parent[0],inverse[0]);
    if (!(std::abs(det)>.0001f)) return false;
    auto project = [&](Point v) {
        return Point{Dot(v,inverse[0]),Dot(v,inverse[1]),Dot(v,inverse[2])}*(1.f/det);
    };
    if (offset)
    {
        *offset = project(delta);
        if (!(Length(*offset)<1200.f)) return false;
    }
    for (unsigned i=0; i<3; ++i)
    {
        local[i] = project(world[i]);
        if (!(Length(local[i])>.25f && Length(local[i])<4.f)) return false;
    }
    return true;
}
} // namespace grip

struct GripBall { GripPoint center; float radius; };
using GripShape = std::array<GripBall,60>;

inline GripShape GripVolumes(const GripJoints& joints)
{
    struct Link { unsigned a,b; float radius; };
    constexpr Link links[] = {
        {0,1,208},{1,2,127},{2,2,142},
        {3,4,88},{4,5,78},{6,7,88},{7,8,78},
        {9,10,127},{10,11,94},{11,12,86},
        {13,14,127},{14,15,94},{15,16,86},
        {5,17,73},{8,18,73}
    };
    GripShape shape{};
    unsigned i = 0;
    for (const auto& link : links)
    {
        const auto a = joints[link.a], b = joints[link.b];
        for (float t : {0.f,1.f/3.f,2.f/3.f,1.f})
            shape[i++] = {{std::lerp(a.x,b.x,t),std::lerp(a.y,b.y,t),std::lerp(a.z,b.z,t)},link.radius};
    }
    return shape;
}

// Required movement along a sidestep. Project each sphere pair onto
// that line, feather the approach at the outer edge and add 11 mm per
// link for the space between samples. The first swing closes about
// 250 mm per tick, so a guard needs two ticks of warning.
inline float GripClearance(const GripShape& swing, const GripShape& guard,
                           FloorPoint shift, FloorPoint away, bool windup)
{
    const float margin = windup ? 660.f : 265.f;
    float distance = 0;
    for (const auto& a : swing)
        for (const auto& b : guard)
        {
            const float dx = a.center.x-b.center.x-shift.x, dz = a.center.z-b.center.z-shift.z;
            const float dy = a.center.y-b.center.y;
            const float along = dx*away.x+dz*away.z;
            const float side = dx*away.z-dz*away.x;
            const float cross = dy*dy+side*side;
            const float radius = a.radius+b.radius+22.f;
            if (cross >= (radius+margin)*(radius+margin)) continue;
            float needed = along + std::sqrt(std::max(0.f,radius*radius-cross));
            if (windup) needed = std::max(needed,(needed+500.f)*.6f);
            const float weight = std::min(1.f,(radius+margin-std::sqrt(cross))/margin);
            distance = std::max(distance,weight*needed);
        }
    return distance;
}

// The leg swing can arrive four ticks later when a running attack
// misses and the guard returns to stance during the spin. Keep its
// approach margin through the transition. Cap the correction and
// consume at most a step of it each tick as the pair clears.
inline float GuardYield(float needed, float previous)
{
    return std::min(640.f,std::clamp(needed,previous-48.f,previous+120.f));
}

// Only the X+A step-in and the crossing arms on release need extra
// room between the two partners. Use their instantaneous hip axis,
// leave the actual handhold in the middle of the spin untouched and
// meet the stock landing path again before the follow-through.
inline FloorPoint MiguelGripEase(FloorPoint player, FloorPoint held, unsigned frame)
{
    // Bring the near knee around the outside of the defender's
    // guard, then lose the lateral lead as the heel lifts.
    constexpr float step[] = {0,16,138,169,184,150,95,60,48,36,24,12};
    constexpr float turn[] = {0,125,188,105,26};
    constexpr float release[] = {25,75,120,100,55,27};
    const bool leaving = frame >= 62 && frame < 68;
    if (frame >= 12 && !leaving) return {};
    const float x = held.x-player.x, z = held.z-player.z;
    const float range = std::hypot(x,z);
    if (range < 1.f || range > 1400.f) return {};
    const float amount = (leaving ? release[frame-62] : step[frame])/range;
    const float side = leaving ? .8f*amount : frame < 5 ? turn[frame]/range : 0.f;
    return {x*amount-z*side,z*amount+x*side};
}

// Co_fumuA00 can run past the arena-controlled entrance after the
// contact frame. Keep its approach, then return a missed entrance to
// the reserved floor by the time the walk replaces it on frame 26.
inline FloorPoint ThrowEntryPose(FloorPoint at, FloorPoint raw, unsigned frame)
{
    if (frame <= 12) return raw;
    const float left = float(25u-std::min(25u,frame))/13.f;
    const float reach = 1040.f * left*left*(3.f - 2.f*left);
    const float dx = raw.x-at.x, dz = raw.z-at.z;
    const float length = std::hypot(dx,dz);
    if (length <= reach) return raw;
    return {at.x+dx*reach/length,at.z+dz*reach/length};
}

// The victim clears Miguel a few samples after the spin. Once clear,
// the attacker's recovery must follow his own sweep against bystanders.
// Mt_rpk_y can finish at frame 125 while Mt_rpk_n continues to 150.
inline bool MiguelReleaseFloor(unsigned posture, std::string_view move, unsigned frame)
{
    return posture == 12 && move == "Mt_rpk_n" && frame >= 72;
}

// A blocked follow-through must not bank the rest of a lunge. When the
// other fighter steps away, consume just the next animation delta. The
// fastest measured step of this release is 59 mm. Ignore origin resets.
inline FloorPoint MiguelReleaseStep(FloorPoint visible, FloorPoint prior, FloorPoint next)
{
    const float x = next.x-prior.x, z = next.z-prior.z;
    if (std::hypot(x,z) > 64.f) return visible;
    return {visible.x+x,visible.z+z};
}

// These unpaired moves can resample an animation offset after body
// contact has been resolved. Never grant another push or change aim.
inline bool RecoveryFloor(unsigned posture, bool walking, bool chord)
{
    // A rise can change from posture 20 to 3 several ticks before
    // native walking is available. Keep contact until then.
    return !walking && !chord && (posture == 2 || posture == 3 || posture == 5 ||
                                  posture == kLaunchPosture || posture == 20);
}

// Camera-relative offsets from the player. Keep the destination reachable
// even when the player is at the front or back edge of the arena.
inline FloorPoint WaitingOffset(unsigned index, float playerDepth)
{
    constexpr FloorPoint slots[] = {{-2200,-650},{2200,650},{-1100,800},{1100,-800}};
    const auto slot = slots[index];
    return {slot.x, std::clamp(playerDepth + slot.z, -kArenaHalfDepth, kArenaHalfDepth) - playerDepth};
}

// Choose once on entry, changed occupancy or repeated obstruction. Coordinates
// are relative to P1 in the fixed stage basis, not relative to enemy facing.
struct SupportSpot
{
    FloorPoint offset{};
    int index = -1;
};

inline SupportSpot ChooseSupport(FloorPoint here, float playerDepth, int previous,
                                 const std::array<SupportSpot,4>& occupied)
{
    constexpr FloorPoint choices[] = {{-1120,-680},{1120,680},{-1120,680},{1120,-680},
                                       {-1950,520},{1950,-520},{-1950,-520},{1950,520}};
    float best = 1.e9f;
    SupportSpot pick;
    int i = 0;
    for (const auto goal : choices)
    {
        const float z = std::clamp(playerDepth+goal.z,-kArenaHalfDepth,kArenaHalfDepth)-playerDepth;
        float score = std::hypot(here.x-goal.x,here.z-z) + std::abs(z-goal.z)*.75f;
        if (here.x*goal.x < 0) score += 800;
        // Keep the nearer support position attractive when the flank is open.
        score += .5f * std::max(0.f,std::abs(goal.x)-1120.f);
        if (i == previous) score -= 250;
        for (const auto& other : occupied)
        {
            if (other.index < 0) continue;
            const float dx = std::abs(goal.x-other.offset.x);
            score += 3*std::max(0.f,1000.f-std::hypot(dx,z-other.offset.z));
            score += std::max(0.f,650.f-dx);
        }
        if (score < best)
        {
            best = score;
            pick = {{goal.x,z},i};
        }
        ++i;
    }
    return pick;
}

inline FloorPoint StepAxis(float dx,float dz,float rightX,float rightZ)
{
    const float along = dx*rightX + dz*rightZ;
    // At a depth-only tie the perpendicular is almost entirely horizontal.
    // Start in screen depth instead of letting a near-zero sign invert it.
    if (std::abs(along) < 50.f) return {-rightZ,rightX};
    const float scale = std::copysign(1.f,along)/std::hypot(dx,dz);
    return {-dz*scale,dx*scale};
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

// Both the root and the displayed pose are swept separately. The native
// spheres can still include the uncorrected translation of a walk cycle
// or a blocked lunge. Measure lean from the pelvis in that same sample.
inline void AnchorBodyCore(BodyCore& core)
{
    auto& torso = core[0];
    auto& pelvis = core[1];
    if (pelvis.radius > 0 && torso.radius > 0)
    {
        torso.offset.x -= pelvis.offset.x;
        torso.offset.z -= pelvis.offset.z;
    }
    pelvis.offset = {};
    // Reject a partial skeleton or a sphere left over from a previous actor.
    if (std::hypot(torso.offset.x,torso.offset.z) >= 900.f) torso = {};
}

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
                                 FloorPoint enemy, const BodyCore& enemyCore, Clip clip,
                                 float limit = kPoseLimit)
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
        const float distance = std::min(limit, BodySeparation(player, playerCore, enemy, enemyCore, dir));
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
        if (moved > 0.01f && moved < limit) attempt({x / moved, z / moved});
        // A packed group can leave only a sideways route open.
        attempt({-away.z, away.x});
        attempt({away.z, -away.x});
    }
    return result;
}


// If a guard lean pins one enemy against another, try translating the
// contacting models together. Only commit a complete, unobstructed move.
// Normally the player stays fixed. A blocked attack can reverse the
// roles, keeping the exhausted defender fixed instead.
template<size_t N, class Bodies, class Clamp>
bool SlideCrowd(std::array<FloorPoint, N>& points, const std::array<FloorPoint, N>& starts,
                const Bodies& bodies, const std::array<bool, N>& active, size_t index,
                FloorPoint to, Clamp clamp, size_t fixed = 0)
{
    if (index == fixed || index >= N || fixed >= N || !active[index] || !active[fixed]) return false;
    std::array<bool, N> moving{};
    moving[index] = true;
    const FloorPoint delta{to.x - points[index].x, to.z - points[index].z};
    auto next = points;
    bool added;
    do
    {
        added = false;
        for (size_t i = 0; i < N; ++i)
        {
            if (!moving[i]) continue;
            const FloorPoint target{points[i].x + delta.x, points[i].z + delta.z};
            const auto bounded = clamp(target);
            if (std::hypot(target.x - bounded.x, target.z - bounded.z) > 0.01f ||
                std::hypot(target.x - starts[i].x, target.z - starts[i].z) > kPoseLimit + 0.01f ||
                BodyTravelFraction(points[i], target, bodies[i].core, points[fixed], bodies[fixed].core) < 1.0f)
                return false;
            next[i] = target;
            for (size_t j = 0; j < N; ++j)
                if (j != fixed && active[j] && !moving[j] &&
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

// A torso can rotate into contact without travelling along the swept path.
// Once the defender has exhausted its correction, shorten the attack pose
// by the residual only. Preserve the gameplay root and the player's walk.
template<size_t N, class Bodies, class Clamp>
FloorPoint LimitAttackPose(const std::array<FloorPoint,N>& points, FloorPoint previous,
                           const Bodies& bodies, const std::array<bool,N>& active, Clamp clamp)
{
    const auto& player = bodies[0].core;
    FloorPoint result = points[0];
    float budget = kPoseLimit;
    for (size_t i = 1; i < N && budget > 0.01f; ++i)
    {
        if (!active[i]) continue;
        const auto clip = [&](FloorPoint to) {
            to = clamp(PoseStep(previous,to));
            const float dx = to.x-result.x, dz = to.z-result.z;
            float fraction = budget / std::max(budget,std::hypot(dx,dz));
            for (size_t j = 1; j < N; ++j)
                if (active[j])
                    fraction = std::min(fraction,BodyTravelFraction(result,to,player,points[j],bodies[j].core));
            return FloorPoint{result.x+fraction*dx,result.z+fraction*dz};
        };
        const auto next = ClearEnemyPose(points[i],bodies[i].core,result,player,clip);
        budget -= std::hypot(next.x-result.x,next.z-result.z);
        result = next;
    }
    return result;
}

// If a rear fighter blocks even the sideways routes, translate the
// touching group only when the direct residual fits every original budget.
// Never spend a second budget after an independent pose correction.
template<size_t N, class Bodies, class Clamp>
void ResolveAttackPose(std::array<FloorPoint,N>& points, const std::array<FloorPoint,N>& starts,
                       FloorPoint previous, const Bodies& bodies, const std::array<bool,N>& active,
                       Clamp clamp)
{
    const auto from = points[0];
    // A small sideways adjustment can leave a pinned torso almost
    // entirely inside its attacker. Keep that candidate in reserve.
    // A group alternative always starts from the same original poses.
    const auto limited = LimitAttackPose(points,previous,bodies,active,clamp);
    for (size_t i = 1; i < N; ++i)
    {
        if (!active[i]) continue;
        const float dx = from.x-points[i].x, dz = from.z-points[i].z;
        const float length = std::hypot(dx,dz);
        if (length < 1.f) continue;
        const FloorPoint away{dx/length,dz/length};
        if (BodySeparation(points[i],bodies[i].core,limited,bodies[0].core,away) < 1.f) continue;
        const float push = BodySeparation(points[i],bodies[i].core,from,bodies[0].core,away);
        if (push < 1.f || push > kPoseLimit) continue;
        const FloorPoint to{from.x+away.x*push,from.z+away.z*push};
        const auto step = PoseStep(previous,to);
        if (step.x != to.x || step.z != to.z) continue;
        if (SlideCrowd(points,starts,bodies,active,0,to,clamp,i)) return;
    }
    points[0] = limited;
}

inline void ClampArenaDepth(float& x,float& z,float centerX,float centerZ,float rightX,float rightZ)
{
    const float depth=-(x-centerX)*rightZ+(z-centerZ)*rightX;
    const float excess=depth-std::clamp(depth,-kArenaHalfDepth,kArenaHalfDepth);
    x+=rightZ*excess;
    z-=rightX*excess;
}
}

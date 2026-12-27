#pragma once
#include <algorithm>
#include <array>
#include <cmath>

namespace tekken_force::classic {

// Force uses a 4096-step rotation table, with six extra fractional bits on
// the camera pitch. Quantize the angles before projecting the floor point.
struct CameraTrack
{
    static constexpr int initialPitch = 10922;
    static constexpr int eyeHeight = 3500, eyeDistance = 7000;
    static constexpr double radians = 6.2831853071795864769 / 4096;
    int pitch = initialPitch, pitchGoal = initialPitch;

    // SLUS 8004F654 selects stage 15 + chapter, returning to 15 for the
    // fifth fight. Stage 18 is the tilted floor at Mishima Fortress.
    static bool Fortress(int chapter) { return chapter == 3; }
    static int Roll(int chapter) { return Fortress(chapter) ? -130 : 0; }

    // The script tests progress in camera coordinates. The floor collision
    // routine (SLUS 80043288..80043330) instead uses the banked X stored
    // at 800B6C0C. Preserve the signed fixed-point shift at the first gate.
    static constexpr int WallCenter(int chapter, int scroll)
    {
        return chapter == 3 ? (4015 * scroll - 811 * eyeHeight) >> 12 : scroll;
    }

    struct Rotation
    {
        int cosine, sine;
        explicit Rotation(int step) :
            cosine(int(std::lround(4096 * std::cos(step * radians)))),
            sine(int(std::lround(4096 * std::sin(step * radians)))) {}
    };

    // SLUS overlay 800B5020. The tracked point is the fighter's floor
    // position. Roll precedes pitch. Every intermediate division truncates
    // toward zero, including the projection of negative X coordinates.
    int Advance(int chapter, int mode, int dx, int z)
    {
        const Rotation bank(Roll(chapter)), tilt(pitch / 64);
        const int across = (bank.cosine * dx - bank.sine * eyeHeight) / 4096;
        const int down = (bank.sine * dx + bank.cosine * eyeHeight) / 4096;
        const int depth = (tilt.cosine * (z + eyeDistance) + tilt.sine * down) / 4096;
        if (depth <= 0) return 0;
        const int vertical = (tilt.cosine * down - tilt.sine * (z + eyeDistance)) / 4096;
        const int sx = 500 * across / depth;
        const int sy = 2500 * vertical / depth / 3;

        // A gate freezes only horizontal travel. In the 188..212 band the
        // previous target remains active, so pitch settles continuously.
        if (sy >= 213) pitchGoal = pitch + 728;
        if (sy < 188) pitchGoal = pitch - 728;
        pitch = std::clamp(pitch + (pitchGoal - pitch) / 8, initialPitch, 65536);
        if (mode == 0) return 5 * std::max(0, sx - 1);
        if (mode == 2) return 5 * (sx - std::clamp(sx, -100, 60));
        return 0;
    }

    using Point = std::array<float,3>;
    struct Pose { Point eye, target, up; };

    // Pitch follows the previous floor sample. A hit can put the torso at
    // the foreground edge well before pitch catches up. Translate the view
    // parallel to its image plane, preserving the lens, pitch and bank.
    // Never feed this render offset back into scroll, walls or spawns.
    struct Framing
    {
        float across = 0, vertical = 0;

        // Start easing inside the border. A sudden displacement only needs
        // an immediate correction for the portion beyond the hard limit.
        static float Follow(float prior, float position, float lo, float hi)
        {
            const float target = position - std::clamp(position,lo+.04f,hi-.04f);
            const float eased = prior + std::clamp((target-prior)*.20f,-.035f,.035f);
            const float offset = std::clamp(eased,position-hi,position-lo);
            return std::abs(offset) < .00001f ? 0.f : offset;
        }

        // An approaching soldier can cross the 2500 unit engagement
        // boundary in one stride while already outside the safe view.
        // Open the margin over the last eight running strides. A distant
        // spawn, even if selected, must never pull the camera away.
        static float ApproachWeight(float range)
        {
            const float t = std::clamp((3300.f-range)/800.f,0.f,1.f);
            return t*t*(3-2*t);
        }

        // A melee opponent near the foreground can fall outside the
        // image even when the player's projection is well inside it.
        // Convert the second torso's safe interval to the player's
        // depth. Give the player priority if the intervals cannot fit.
        static float Pair(float prior, float player, float other, float ratio, float lo, float hi,
                          float flank = 0, float flankRatio = 0,
                          float weight = 1, float flankWeight = 1)
        {
            const float minimum = (other - hi + .04f)*ratio;
            const float maximum = (other - lo - .04f)*ratio;
            const float solo = player - std::clamp(player,lo+.04f,hi-.04f);
            float goal = solo + weight*(std::clamp(solo,minimum,maximum)-solo);
            // Admit a second opponent only within the shared safe area.
            // If all three cannot fit, retain the player and primary threat.
            if (flankRatio > 0)
            {
                const float a = std::max(minimum,(flank-hi+.04f)*flankRatio);
                const float b = std::min(maximum,(flank-lo-.04f)*flankRatio);
                if (a <= b) goal += flankWeight*(std::clamp(goal,a,b)-goal);
            }
            // A change of attack owner must not snap the view.
            const float next = prior + std::clamp((goal-prior)*.2f,-.035f,.035f);
            return std::clamp(next,player-hi,player-lo);
        }

        // Called once per tick on a fresh script pose, never at publication.
        void Apply(Pose& pose, const Point& torso, float projectionX, float projectionY,
                   const Point* opponent = nullptr, const Point* flank = nullptr,
                   float weight = 1, float flankWeight = 1)
        {
            const auto& u = pose.up;
            Point f{}, delta{};
            for (unsigned i=0; i<3; ++i)
            {
                f[i] = pose.target[i]-pose.eye[i];
                delta[i] = torso[i]-pose.eye[i];
            }
            const float length = std::hypot(f[0],f[1],f[2]);
            if (!(length > 1 && projectionX > 0 && projectionY > 0)) return;
            for (float& c : f) c /= length;
            const Point right{f[1]*u[2]-f[2]*u[1],f[2]*u[0]-f[0]*u[2],f[0]*u[1]-f[1]*u[0]};
            const auto dot = [&](const Point& axis) {
                return delta[0]*axis[0]+delta[1]*axis[1]+delta[2]*axis[2];
            };
            const float depth = dot(f);
            if (!(depth > 100)) return;
            // Normalized device coordinates. Leave space below the HUD
            // and above the bottom edge for the flattened knockdown pose.
            const float x = dot(right)*projectionX/depth, y = dot(u)*projectionY/depth;
            if (opponent)
                for (unsigned i=0; i<3; ++i) delta[i] = (*opponent)[i]-pose.eye[i];
            const float second = opponent ? dot(f) : 0;
            if (second > 100)
            {
                const float ox = dot(right)*projectionX/second, oy = dot(u)*projectionY/second;
                if (flank)
                    for (unsigned i=0; i<3; ++i) delta[i] = (*flank)[i]-pose.eye[i];
                const float third = flank ? dot(f) : 0;
                const float ratio = third > 100 ? third/depth : 0;
                across = Pair(across,x,ox,second/depth,-.94f,.94f,
                    ratio ? dot(right)*projectionX/third : 0.f,ratio,weight,flankWeight);
                vertical = Pair(vertical,y,oy,second/depth,-.79f,.73f,
                    ratio ? dot(u)*projectionY/third : 0.f,ratio,weight,flankWeight);
            }
            else
            {
                across = Follow(across,x,-.94f,.94f);
                vertical = Follow(vertical,y,-.79f,.73f);
            }
            for (unsigned i=0; i<3; ++i)
            {
                const float shift = depth*(across*right[i]/projectionX + vertical*u[i]/projectionY);
                pose.eye[i] += shift;
                pose.target[i] += shift;
            }
        }
    };

    // The original vertical projection is (2500 / 3) pixels per unit
    // slope over a 240-pixel half screen. Match the floor at center depth
    // with TTT2's lens, leaving the tracked pitch and its timing untouched.
    static float EyeSlope(float projectionY)
    {
        constexpr double slope = double(eyeHeight) / eyeDistance;
        constexpr double originalY = 2500.0 / (3 * 240);
        if (!(projectionY > 1.f && projectionY < 9.f)) return float(slope);
        const double t = std::tan((initialPitch / 64) * radians);
        const double goal = (slope - t) / (1 + slope * t) * originalY / projectionY;
        return float((goal + t) / (1 - goal * t));
    }

    Pose View(int chapter, Point floor, float rx, float rz, float distance, float projectionY) const
    {
        // On the banked floor the foreground right corner projects farther
        // out. Keep a constant margin rather than zooming during an attack.
        if (Fortress(chapter)) distance *= 1.035f;
        const double roll = Roll(chapter) * radians;
        const double angle = (pitch / 64) * radians;
        const float sr = float(std::sin(roll)), cr = float(std::cos(roll));
        const float sp = float(std::sin(angle)), cp = float(std::cos(angle));
        const Point eye{floor[0] - rz * distance, floor[1] + distance * EyeSlope(projectionY),
                        floor[2] + rx * distance};
        const Point target{eye[0] + distance * (sr * sp * rx + cp * rz),
                           eye[1] - distance * cr * sp,
                           eye[2] + distance * (sr * sp * rz - cp * rx)};
        const Point up{-sr * cp * rx + sp * rz, cr * cp, -sr * cp * rz - sp * rx};
        return {eye, target, up};
    }
};

} // namespace tekken_force::classic

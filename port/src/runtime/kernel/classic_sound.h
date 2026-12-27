#pragma once
#include "classic_cues.h"
#include <algorithm>
#include <atomic>
#include <cstddef>

namespace tekken_force::classic::sound {

// Gameplay posts only edges. The gameplay clock owns the 45-tick delay
// between Pickup and Chicken, so pausing does not advance that delay.
inline constexpr unsigned resetBit = 1u << 7, advanceBit = 1u << 8, clearBit = 1u << 9;
inline std::atomic<unsigned> pending{0};
inline void Reset() { pending.store(resetBit, std::memory_order_relaxed); }
inline void Advance() { pending.fetch_or(advanceBit, std::memory_order_relaxed); }
inline void Clear() { pending.fetch_or(clearBit, std::memory_order_relaxed); }
inline void Pickup() { pending.fetch_or(1, std::memory_order_relaxed); }
inline void Chicken() { pending.fetch_or(1u << 6, std::memory_order_relaxed); }
inline void Countdown(int seconds)
{
    if (seconds >= 1 && seconds <= 5)
        pending.fetch_or(1u << seconds, std::memory_order_relaxed);
}

class Mixer
{
    struct Voice
    {
        const Clip* clip = nullptr;
        double position = 0;

        float Next()
        {
            if (!clip) return 0;
            const auto i = static_cast<unsigned>(position);
            const float a = clip->pcm[i], b = i + 1 < clip->size ? clip->pcm[i + 1] : 0;
            const float value = (a + (b - a) * float(position - i)) * (clip->gain / 32768.f);
            position += clip->rate / 48000.;
            if (position >= clip->size) clip = nullptr;
            return value;
        }
    };
    // Original noise effects at the driver's 48 kHz. Keep the generator
    // local to this voice, independent of the gameplay random streams.
    struct Transition
    {
        enum Kind { Silent, Swish, Thud } kind = Silent;
        unsigned age = 0;
        std::uint32_t seed = 0x764b291du;
        float fast = 0, slow = 0;

        float Next()
        {
            if (kind == Silent) return 0;
            const bool impact = kind == Thud;
            const unsigned frames = impact ? 10080u : 6720u; // 210 or 140 ms
            const float attack = std::min(1.f, age / (impact ? 48.f : 1536.f));
            const float tail = float(frames - 1 - age) / frames;
            seed = seed * 1664525u + 1013904223u;
            const float noise = float(seed >> 8) / 8388608.f - 1.f;
            // The swish opens up as it fades. The clear impact has a
            // short, bright edge over a much lower filtered noise burst.
            fast += (impact ? .068f : .5f - .32f * tail) * (noise - fast);
            slow += (impact ? .018f : .07f) * (fast - slow);
            const float edge = std::max(0.f, 1.f - age / 720.f);
            const float sample = impact ? .55f * slow + .10f * edge * (noise - fast)
                                        : .20f * (fast - slow);
            if (++age == frames) kind = Silent;
            return sample * attack * tail * tail;
        }
    } transition;

    // As in 800753BC the announcer calls share a voice. A new digit
    // interrupts an earlier call. The pickup effect has its own channel.
    Voice effect, announcer;

public:
    bool Mix(std::uint32_t driver, float* output, std::size_t frames, std::size_t channels)
    {
        if (driver != 0x41550000u || channels < 2 || frames == 0) return false;
        const unsigned mask = pending.exchange(0, std::memory_order_relaxed);
        if (mask & resetBit) { effect = {}; announcer = {}; transition = {}; }
        if (mask & clearBit) transition = {Transition::Thud};
        else if (mask & advanceBit) transition = {Transition::Swish};
        if (mask & 1) effect = {&clips[0]};
        for (unsigned i = 6; i != 0; --i)
            if (mask & (1u << i)) announcer = {&clips[i]};
        bool audible = false;
        for (std::size_t i = 0; i < frames; ++i, output += channels)
        {
            if (!effect.clip && !announcer.clip && transition.kind == Transition::Silent) break;
            const float sample = effect.Next() + announcer.Next() + transition.Next();
            if (!sample) continue;
            audible = true;
            output[0] = std::clamp(output[0] + sample, -1.f, 1.f);
            output[1] = std::clamp(output[1] + sample, -1.f, 1.f);
        }
        return audible;
    }
};
} // namespace tekken_force::classic::sound

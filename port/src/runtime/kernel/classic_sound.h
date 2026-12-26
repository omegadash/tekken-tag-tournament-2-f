#pragma once
#include "classic_cues.h"
#include <algorithm>
#include <atomic>
#include <cstddef>

namespace tekken_force::classic::sound {

// Gameplay posts only edges. The gameplay clock owns the 45-tick delay
// between Pickup and Chicken, so pausing does not advance that delay.
inline constexpr unsigned clear = 1u << 7;
inline std::atomic<unsigned> pending{0};
inline void Reset() { pending.store(clear, std::memory_order_relaxed); }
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
    // As in 800753BC the announcer calls share a voice. A new digit
    // interrupts an earlier call. The pickup effect has its own channel.
    Voice effect, announcer;

public:
    bool Mix(std::uint32_t driver, float* output, std::size_t frames, std::size_t channels)
    {
        if (driver != 0x41550000u || channels < 2 || frames == 0) return false;
        const unsigned mask = pending.exchange(0, std::memory_order_relaxed);
        if (mask & clear) { effect = {}; announcer = {}; }
        if (mask & 1) effect = {&clips[0]};
        for (unsigned i = 6; i != 0; --i)
            if (mask & (1u << i)) announcer = {&clips[i]};
        bool audible = false;
        for (std::size_t i = 0; i < frames && (effect.clip || announcer.clip); ++i, output += channels)
        {
            const float sample = effect.Next() + announcer.Next();
            if (!sample) continue;
            audible = true;
            output[0] = std::clamp(output[0] + sample, -1.f, 1.f);
            output[1] = std::clamp(output[1] + sample, -1.f, 1.f);
        }
        return audible;
    }
};
} // namespace tekken_force::classic::sound

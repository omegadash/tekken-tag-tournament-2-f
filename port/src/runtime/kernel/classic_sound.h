#pragma once
#include "classic_cues.h"
#include <algorithm>
#include <atomic>
#include <cstddef>

namespace tekken_force::classic::sound {

// Gameplay posts only edges. The gameplay clock owns the 45-tick delay
// between Pickup and Chicken, so pausing does not advance that delay.
inline constexpr unsigned resetBit = 1u << 7, advanceBit = 1u << 8, clearBit = 1u << 9;
inline constexpr unsigned koBit = 1u << 10, tallyBit = 1u << 11;
inline constexpr unsigned gateBit = 1u << 12, lostBit = 1u << 13;
inline std::atomic<unsigned> pending{0};
inline void Gate() { pending.fetch_or(gateBit, std::memory_order_relaxed); }
inline void Lost() { pending.fetch_or(lostBit, std::memory_order_relaxed); }
inline void Knockout() { pending.fetch_or(koBit, std::memory_order_relaxed); }
inline void Tally() { pending.fetch_or(tallyBit, std::memory_order_relaxed); }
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
        enum Kind { Silent, Swish, Thud, Latch, Drop } kind = Silent;
        unsigned age = 0;
        std::uint32_t seed = 0x764b291du;
        float fast = 0, slow = 0;

        float Next()
        {
            if (kind == Silent) return 0;
            if (kind == Latch || kind == Drop)
            {
                // A gate catches twice, with a faint second contact.
                // A failed attempt gets one longer, muffled fall. Both
                // use aperiodic filtered noise and the same reset path.
                const bool gate = kind == Latch;
                const unsigned duration = gate ? 10560u : 14400u;
                const bool second = gate && age >= 4320;
                const unsigned local = second ? age-4320 : age;
                const unsigned span = second ? duration-4320 : gate ? 4320 : duration;
                const float tail = float(span-1-local)/span;
                const float rise = std::min(1.f,local/(gate ? 40.f : 280.f));
                seed = seed*1664525u + 1013904223u;
                const float raw = float(seed >> 8)/8388608.f-1.f;
                fast += (gate ? .31f : .035f + .1f*tail)*(raw-fast);
                slow += (gate ? .052f : .023f)*(fast-slow);
                const float sound = gate ? (fast-slow)*(second ? .13f : .22f)
                                         : slow*.64f + (fast-slow)*.085f*tail;
                if (++age == duration) kind = Silent;
                return sound*rise*tail*tail;
            }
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

    // Separate noise-only transients leave native impacts and voices
    // running. A narrow wooden catch for the counter, then a lighter
    // mechanical click for each of the three result columns.
    struct Counter
    {
        unsigned age = 0, length = 0;
        std::uint32_t seed = 0xc5917a8du;
        float body = 0;
        float Next()
        {
            if (age == length) return 0;
            const bool click = length == 1680;
            seed = seed*1664525u + 1013904223u;
            const float white = float(seed >> 8) / 8388608.f - 1.f;
            body += (white-body)*(click ? .56f : .135f);
            const float ramp = std::min(age/24.f,1.f);
            const float tail = float(length-1-age)/length;
            const float tap = std::max(0.f,1.f-age/390.f);
            const float value = click ? .114f*(white-body) : .27f*body + .063f*tap*(white-body);
            ++age;
            return value*ramp*tail*tail;
        }
    } counter;

    // As in 800753BC the announcer calls share a voice. A new digit
    // interrupts an earlier call. The pickup effect has its own channel.
    Voice effect, announcer;

public:
    bool Mix(std::uint32_t driver, float* output, std::size_t frames, std::size_t channels)
    {
        if (driver != 0x41550000u || channels < 2 || frames == 0) return false;
        const unsigned mask = pending.exchange(0, std::memory_order_relaxed);
        if (mask & resetBit) { effect = {}; announcer = {}; transition = {}; counter = {}; }
        if (mask & koBit) counter = {0,4560}; // 95 ms
        else if (mask & tallyBit) counter = {0,1680}; // 35 ms
        if (mask & clearBit) transition = {Transition::Thud};
        else if (mask & lostBit) transition = {Transition::Drop};
        else if (mask & gateBit) transition = {Transition::Latch};
        else if (mask & advanceBit) transition = {Transition::Swish};
        if (mask & 1) effect = {&clips[0]};
        for (unsigned i = 6; i != 0; --i)
            if (mask & (1u << i)) announcer = {&clips[i]};
        bool audible = false;
        for (std::size_t i = 0; i < frames; ++i, output += channels)
        {
            if (!effect.clip && !announcer.clip && transition.kind == Transition::Silent &&
                counter.age == counter.length) break;
            const float sample = effect.Next() + announcer.Next() + transition.Next() + counter.Next();
            if (!sample) continue;
            audible = true;
            output[0] = std::clamp(output[0] + sample, -1.f, 1.f);
            output[1] = std::clamp(output[1] + sample, -1.f, 1.f);
        }
        return audible;
    }
};
} // namespace tekken_force::classic::sound

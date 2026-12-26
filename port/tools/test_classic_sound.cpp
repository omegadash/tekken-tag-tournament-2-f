#ifdef NDEBUG
#undef NDEBUG
#endif
#include "../src/runtime/kernel/classic_sound.h"
#include <array>
#include <cassert>
#include <cmath>
#include <cstdio>

namespace {
using namespace tekken_force::classic::sound;
constexpr unsigned driver = 0x41550000u;
using Frame = std::array<float, 256 * 6>;

void TestCue(unsigned index)
{
    Mixer mixer;
    Frame data{};
    Reset();
    if (!index) Pickup();
    else if (index == 6) Chicken();
    else Countdown(int(index));
    assert(!mixer.Mix(driver + 1, data.data(), 256, 6));
    assert(data == Frame{});

    const auto& cue = clips[index];
    unsigned heard = 0;
    double pos = 0;
    for (unsigned block = 0; block < 160; ++block)
    {
        data.fill(0);
        const bool mixed = mixer.Mix(driver, data.data(), 256, 6);
        bool audible = false;
        for (unsigned i = 0; i < data.size(); i += 6, pos += cue.rate / 48000.)
        {
            const auto j = unsigned(pos);
            double expected = 0;
            if (j < cue.size)
            {
                const double a = cue.pcm[j], b = j + 1 < cue.size ? cue.pcm[j + 1] : 0;
                expected = (a + (b - a) * (pos - j)) * cue.gain / 32768.;
            }
            assert(std::abs(data[i] - expected) < 0.000001);
            assert(data[i] == data[i + 1]);
            for (unsigned channel = 2; channel < 6; ++channel) assert(!data[i + channel]);
            if (data[i] != 0) { audible = true; ++heard; }
        }
        assert(mixed == audible);
    }
    assert(heard > 1000 && pos >= cue.size);
}
}

int main()
{
    using namespace tekken_force::classic::sound;
    for (unsigned i = 0; i < 7; ++i) TestCue(i);
    Mixer mixer;
    Frame data;
    data.fill(1.f);
    Pickup();
    Chicken();
    assert(mixer.Mix(driver, data.data(), 256, 6));
    for (float v : data) assert(std::abs(v) <= 1.f);
    Reset();
    Countdown(6);
    Countdown(0);
    data.fill(0.5f);
    assert(!mixer.Mix(driver, data.data(), 256, 6));
    for (float v : data) assert(v == 0.5f);
    std::puts("Verified seven Force cues, timing, stereo routing and reset.");
}

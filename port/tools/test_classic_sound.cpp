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

Frame TestTransition(void (*post)(), unsigned duration)
{
    Mixer mixer;
    Frame first{}, data{};
    Reset();
    post();
    assert(!mixer.Mix(driver+1,data.data(),256,6));
    assert(!mixer.Mix(driver,data.data(),256,1));
    assert(!mixer.Mix(driver,data.data(),0,6));
    assert(data == Frame{});
    float peak = 0;
    for (unsigned start = 0; start < duration+256; start += 256)
    {
        data.fill(0);
        assert(mixer.Mix(driver,data.data(),256,6) == (start < duration));
        if (!start) first = data;
        for (unsigned i = 0; i < 256; ++i)
        {
            const float sample = data[6*i];
            assert(std::isfinite(sample) && data[6*i+1] == sample);
            for (unsigned ch = 2; ch < 6; ++ch) assert(!data[6*i+ch]);
            if (!start && !i) assert(!sample);
            if (start+i >= duration-1) assert(!sample);
            peak = std::max(peak,std::abs(sample));
        }
    }
    assert(peak > .03f && peak < .3f);
    // Restart with a different block boundary, then cancel during playback.
    post();
    data.fill(0);
    assert(mixer.Mix(driver,data.data(),73,6));
    assert(mixer.Mix(driver,data.data()+73*6,183,6));
    assert(data == first);
    post();
    Reset();
    data.fill(0);
    assert(!mixer.Mix(driver,data.data(),256,6));
    assert(data == Frame{});
    return first;
}

void TestOverlap()
{
    const Frame swish = TestTransition(Advance,6720);
    const Frame thud = TestTransition(Clear,10080);
    assert(swish != thud);
    const Frame gate = TestTransition(Gate,10560);
    const Frame lost = TestTransition(Lost,14400);
    assert(gate != lost && gate != swish && lost != thud);
    const Frame ko = TestTransition(Knockout,4560);
    const Frame tick = TestTransition(Tally,1680);
    assert(ko != tick);

    // Duplicate publications before the mixer callback must not double
    // the amplitude or cancel the independent transition voice.
    Mixer combo;
    Frame played{};
    Reset();
    Knockout();
    Advance();
    Knockout();
    assert(combo.Mix(driver,played.data(),256,6));
    for (unsigned i=0; i<played.size(); ++i)
        assert(std::abs(played[i]-swish[i]-ko[i])<1e-6f);

    Reset();
    Advance();
    Gate();
    Lost();
    played.fill(0);
    assert(combo.Mix(driver,played.data(),256,6) && played == lost);

    Mixer mixer;
    Frame voices{};
    Reset();
    Pickup();
    Chicken();
    assert(mixer.Mix(driver,voices.data(),256,6));
    for (bool clearStage : {false,true})
    {
        Frame data{};
        for (unsigned i = 0; i < data.size(); i += 6)
        {
            data[i] = .99f;
            data[i+1] = -.99f;
        }
        Reset();
        Pickup();
        Chicken();
        if (clearStage) Clear();
        Advance(); // If both edges arrive in the same block, clear wins.
        assert(mixer.Mix(driver,data.data(),256,6));
        bool high = false, low = false;
        for (unsigned i = 0; i < data.size(); i += 6)
        {
            const float sum = voices[i] + (clearStage ? thud[i] : swish[i]);
            assert(std::abs(data[i]) <= 1.f && std::abs(data[i+1]) <= 1.f);
            assert(std::abs(data[i] - std::clamp(.99f + sum,-1.f,1.f)) < 1e-6f);
            assert(std::abs(data[i+1] - std::clamp(-.99f + sum,-1.f,1.f)) < 1e-6f);
            high |= data[i] == 1.f;
            low |= data[i+1] == -1.f;
            for (unsigned ch = 2; ch < 6; ++ch) assert(!data[i+ch]);
        }
        assert(high && low);
    }
    Reset();
}
}

int main()
{
    using namespace tekken_force::classic::sound;
    for (unsigned i = 0; i < 7; ++i) TestCue(i);
    TestOverlap();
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
    std::puts("Verified seven Force clips and six procedural cues, timing, stereo routing, clipping and reset.");
}

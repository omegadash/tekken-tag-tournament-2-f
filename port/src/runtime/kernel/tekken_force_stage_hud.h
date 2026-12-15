#pragma once
#include "gpu_render.h"
#include "tekken_force_stage.h"
#include <algorithm>
#include <cstdio>
#include <cmath>
#include <vector>
#include <string_view>

namespace tekken_force {
// Compact bitmap lettering for the existing 1280 x 720 Force overlay.
inline void StageHud(std::vector<GpuOverlayRect>& rects, const Stage& stage,
                     float along, const char* bossName)
{
    auto box = [&](float x, float y, float w, float h, unsigned rgb) {
        rects.push_back({x/1280, y/720, w/1280, h/720,
                         ((rgb >> 16) & 255)/255.f, ((rgb >> 8) & 255)/255.f, (rgb & 255)/255.f});
    };
    constexpr unsigned navy = 0x10192b, gold = 0xffcd46, white = 0xf5f8ff;
    auto text = [&](std::string_view line, float center, float y, float size, unsigned color) {
        constexpr std::string_view alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789/-+";
        constexpr unsigned char glyph[][7] = {
            {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{15,16,16,16,16,16,15},
            {30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
            {15,16,16,19,17,17,15},{17,17,17,31,17,17,17},{31,4,4,4,4,4,31},
            {7,2,2,2,2,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
            {17,27,21,21,17,17,17},{17,25,25,21,19,19,17},{14,17,17,17,17,17,14},
            {30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
            {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},
            {17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
            {17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
            {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},
            {30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
            {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},
            {14,17,17,15,1,1,14},{1,1,2,4,8,16,16},{0,0,0,31,0,0,0},{0,4,4,31,4,4,0}};
        static_assert(std::size(glyph) == alphabet.size());
        float x = center - (float(line.size()) * 6 - 1) * size / 2;
        for (char c : line)
        {
            const auto index = alphabet.find(c >= 'a' && c <= 'z' ? char(c - 'a' + 'A') : c);
            if (index != alphabet.npos)
                for (int row = 0; row < 7; ++row)
                    for (int col = 0; col < 5; )
                    {
                        const int start = col;
                        while (col < 5 && (glyph[index][row] & (16 >> col))) ++col;
                        if (col > start) box(x + start*size, y + row*size, (col-start)*size, size, color);
                        else ++col;
                    }
            x += 6 * size;
        }
    };
    char label[48];
    if (stage.Boss()) std::snprintf(label, sizeof(label), "BOSS  %.20s", bossName);
    else std::snprintf(label, sizeof(label), "WAVE %u/4   KO %02u", stage.wave+1, stage.defeated);
    box(880, 64, 340, 44, navy);
    box(880, 64, 5, 44, gold);
    text(label, 1050, 76, std::min(3.f, 52.f/float(std::string_view(label).size())), white);
    std::snprintf(label, sizeof(label), "SCORE %05u", stage.score);
    box(1030, 108, 190, 30, navy);
    text(label, 1125, 116, 2, gold);
    if (stage.phase == Phase::Advance)
    {
        box(1010, 290, 200, 78, navy);
        text("GO", 1070, 304, 6, gold);
        box(1124, 320, 54, 10, gold);
        for (int i = -4; i <= 4; ++i) box(1184.f - std::abs(i)*6, 322.f+i*6, 12, 6, gold);
        box(1010, 362, 200*std::clamp(1-(stage.gate-along)/Stage::travel,0.f,1.f), 6, gold);
    }
    if (stage.Finished())
    {
        const bool won = stage.phase == Phase::Clear;
        box(300, 247, 680, 186, navy);
        box(300, 247, 680, 6, won ? gold : 0xf55245);
        text(won ? "STAGE CLEAR" : "GAME OVER", 640, 277, 8, won ? gold : 0xff776a);
        text("BACK + A  RETRY", 640, 359, 3, white);
        text("START  MENU", 640, 397, 2, gold);
    }
}
}

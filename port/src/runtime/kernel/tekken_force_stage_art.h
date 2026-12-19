#pragma once
#include "tekken_force_stage_hud.h"
#include <objidl.h>
#include <gdiplus.h>
#include <cwchar>
#include <vector>
#pragma comment(lib, "gdiplus.lib")

namespace tekken_force::art {
using namespace Gdiplus;

// Premultiplied BGRA. The top strip holds the counters, the lower strip
// holds either the advance prompt or the result. Draw at twice 720p size.
constexpr int width = 768, height = 288, scale = 2;
struct GraphicsSession
{
    ULONG_PTR token = 0;
    GraphicsSession()
    {
        GdiplusStartupInput input;
        GdiplusStartup(&token, &input, nullptr);
    }
    ~GraphicsSession() { if (token) GdiplusShutdown(token); }
};

constexpr ARGB silver = 0xffb5c4d7, gold = 0xffffad29, ice = 0xff31caff, red = 0xffff4931;
inline void Plate(Graphics& g, float x, float y, float w, float h, ARGB accent)
{
    const PointF points[] = {{x+10,y},{x+w,y},{x+w-10,y+h},{x,y+h}};
    LinearGradientBrush fill(PointF(x,y), PointF(x,y+h), Color(0xea153442), Color(0xe0000208));
    g.FillPolygon(&fill, points, 4);
    Pen dark(Color(0xde030611), 4), rim(Color(0xff92aaba), 1);
    g.DrawPolygon(&dark, points, 4);
    g.DrawPolygon(&rim, points, 4);
    Pen light(Color(accent), 2);
    g.DrawLine(&light, x+2,y+h-2, x+w-11,y+h-2);
    SolidBrush gleam(Color(0x25ffffff));
    const PointF top[] = {{x+11,y+1},{x+w-2,y+1},{x+w-5,y+h*.36f},{x+7,y+h*.36f}};
    g.FillPolygon(&gleam, top, 4);
}

// Fit the ink bounds (including long fighter names), keeping a common
// baseline and the wide italic proportions of the Practice menu.
inline void Label(Graphics& g, const wchar_t* text, float cx, float cy, float w, float h,
                  ARGB bottom = silver, bool title = false)
{
    FontFamily face(L"Arial Black");
    const auto* font = face.IsAvailable() ? &face : FontFamily::GenericSansSerif();
    GraphicsPath path;
    path.AddString(text, -1, font, FontStyleRegular, 64.f, PointF(0,0), nullptr);
    RectF bounds;
    path.GetBounds(&bounds);
    if (bounds.Width <= 0 || bounds.Height <= 0) return;
    const float sy = h/bounds.Height;
    const float sx = std::min(w/bounds.Width, sy * 1.22f);
    const float shear = -.25f * sy;
    Matrix transform(sx, 0, shear, sy, cx - sx*(bounds.X + bounds.Width/2) - shear*(bounds.Y + bounds.Height/2),
                     cy - sy*(bounds.Y + bounds.Height/2));
    path.Transform(&transform);
    const float edge = title ? 7.f : 3.f;
    Pen outline(Color(0xff080812), edge);
    outline.SetLineJoin(LineJoinRound);
    if (title)
    {
        Pen glow(Color(bottom), edge+3);
        glow.SetLineJoin(LineJoinRound);
        g.DrawPath(&glow, &path);
    }
    g.DrawPath(&outline, &path);
    LinearGradientBrush ink(PointF(cx,cy-h*.51f), PointF(cx,cy+h*.51f), Color(0xffffffff), Color(bottom));
    g.FillPath(&ink, &path);
}

inline bool Raster(const StageHud& hud, std::vector<uint32_t>& pixels)
{
    static GraphicsSession session;
    if (!session.token) return false;
    pixels.assign(width*height*scale*scale, 0);
    Bitmap bitmap(width*scale, height*scale, width*scale*4, PixelFormat32bppPARGB,
                  reinterpret_cast<BYTE*>(pixels.data()));
    Graphics g(&bitmap);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.ScaleTransform(float(scale), float(scale));
    wchar_t value[32];
    if (hud.difficultyChoice >= 0)
    {
        constexpr const wchar_t* names[] = {L"EASY", L"NORMAL", L"HARD", L"VERY HARD"};
        constexpr const wchar_t* hints[] = {
            L"Slower approaches and longer openings",
            L"Standard attack timing and recovery",
            L"Faster approaches and shorter openings",
            L"Quick attacks with little time between them"
        };
        Label(g, L"TEKKEN FORCE", 384, 20, 280, 15, gold);
        Label(g, L"ENEMY DIFFICULTY", 384, 68, 610, 39, ice, true);
        for (int i = 0; i < 4; ++i)
        {
            const bool active = hud.difficultyChoice == i;
            const float x = 113.f + 181.f * i;
            Plate(g, x-92, 120, 184, 56, active ? gold : ice);
            if (active)
            {
                SolidBrush tint(Color(0x88cb6200));
                const PointF corners[] = {{x-81,121},{x+90,121},{x+81,174},{x-90,174}};
                g.FillPolygon(&tint, corners, 4);
                SolidBrush marker{Color(gold)};
                const PointF arrow[] = {{x-10,101},{x+10,101},{x,113}};
                g.FillPolygon(&marker, arrow, 3);
            }
            Label(g, names[i], x, 148, 147, active ? 21 : 17, active ? gold : silver);
        }
        Label(g, hints[hud.difficultyChoice], 384, 207, 610, 16);
        Label(g, L"LEFT / RIGHT    SELECT", 292, 259, 250, 13, ice);
        Label(g, L"A    CONFIRM", 526, 259, 160, 13, gold);
        return g.GetLastStatus() == Ok;
    }
    if (hud.pauseChoice >= 0)
    {
        constexpr const wchar_t* rows[] = {L"Retry Run", L"Retry Stage", L"Character Select",
                                           L"Change Difficulty", L"Exit"};
        constexpr const wchar_t* hints[] = {L"Start again from Stage 1", L"Restart this stage at full health",
            L"Choose a fighter for a new run", L"Adjust enemies for this run", L"Return to the main menu"};
        constexpr const wchar_t* levels[] = {L"EASY", L"NORMAL", L"HARD", L"VERY HARD"};
        Label(g,L"TEKKEN FORCE",173,44,275,17,gold);
        Label(g,L"PAUSED",173,94,278,43,ice,true);
        Label(g,hud.arena == Stage::tulip ? L"STAGE 1 / 2" : L"STAGE 2 / 2",172,150,180,15);
        Label(g,levels[unsigned(hud.difficulty)],172,183,196,16,gold);
        for (int i=0; i<5; ++i)
        {
            const bool active = i == hud.pauseChoice;
            const float y = 8.f + 44.f*i;
            Plate(g,335,y,408,39,active ? gold : ice);
            if (active)
            {
                SolidBrush tint(Color(0x99cb6200));
                const PointF corners[] = {{346,y+1},{741,y+1},{732,y+37},{337,y+37}};
                g.FillPolygon(&tint,corners,4);
                Label(g,L">",370,y+19,18,14,gold);
            }
            Label(g,rows[i],539,y+19,305,active ? 21 : 17,active ? gold : silver);
        }
        Label(g,hints[hud.pauseChoice],539,248,400,14);
        Label(g,L"A   SELECT      B   RESUME",172,248,275,13,ice);
        return g.GetLastStatus() == Ok;
    }
    if (hud.loading)
    {
        Plate(g, 52, 97, 664, 115, ice);
        Label(g, L"TEKKEN FORCE", 384, 124, 400, 18, gold);
        Label(g, hud.arena == Stage::tulip ? L"STAGE  1 / 2" : L"STAGE  2 / 2",
              384, 173, 540, 43, ice, true);
        Plate(g, 151, 220, 466, 41, silver);
        Label(g, L"LOADING", 267, 240, 176, 15);
        std::swprintf(value, 32, L"SCORE   %05u", hud.score);
        Label(g, value, 492, 240, 192, 15, gold);
        return g.GetLastStatus() == Ok;
    }
    const bool boss = hud.wave > Stage::bossWave;
    Plate(g, 16, 37, 146, 27, ice);
    Label(g, hud.arena == Stage::tulip ? L"STAGE 1 / 2" : L"STAGE 2 / 2", 89, 51, 122, 11, ice);
    Plate(g, 174, 37, 188, 27, gold);
    Label(g, L"SCORE", 225, 51, 72, 11, gold);
    std::swprintf(value, 32, L"%05u", hud.score);
    Label(g, value, 307, 51, 79, 13);
    Plate(g, 6, 5, 366, 34, boss ? red : ice);
    if (boss)
    {
        Label(g, L"BOSS", 61, 22, 73, 16, red);
        const std::wstring name(hud.boss.begin(), hud.boss.end());
        Label(g, name.empty() ? L"CHALLENGER" : name.c_str(), 230, 22, 235, 16);
    }
    else
    {
        Label(g, L"WAVE", 68, 22, 87, 15, ice);
        std::swprintf(value, 32, L"%u / %u", hud.wave, Stage::bossWave);
        Label(g, value, 156, 22, 69, 17);
        Label(g, L"K.O.", 251, 22, 62, 15, ice);
        std::swprintf(value, 32, L"%02u", hud.defeated);
        Label(g, value, 318, 22, 52, 17);
    }
    // Pickup and progress fill occupy unused space beside the counter.
    LinearGradientBrush emerald(Point(0,10), Point(0,54), Color(0xff5dffc5), Color(0xff006744));
    Pen shadow(Color(0xff02120e), 5), rim(Color(0xffdcfff7), 2);
    SolidBrush white(Color(0xffffffff)), progress{Color(gold)};
    g.DrawEllipse(&shadow, 396, 12, 40, 40);
    g.FillEllipse(&emerald, 396, 12, 40, 40);
    g.DrawEllipse(&rim, 396, 12, 40, 40);
    g.FillRectangle(&white, 403, 28, 26, 8);
    g.FillRectangle(&white, 412, 19, 8, 26);
    g.FillRectangle(&progress, 456, 20, 180, 4);
    // One atlas, like the score and GO plates. Moving a marker only
    // changes the destination viewport, never the uploaded texture.
    const Point chevron[] = {{660,20},{681,27},{702,20},{681,44}};
    const Point facet[] = {{660,20},{681,27},{681,44}};
    Pen bevel(Color(0xffffedb5), 1.5f), border(Color(0xff080812), 5.f);
    border.SetLineJoin(LineJoinRound);
    LinearGradientBrush amber(Point(0,20),Point(0,45),Color(0xffffed93),Color(0xffff8108));
    SolidBrush shine(Color(0x80fffcd7));
    g.DrawPolygon(&border,chevron,4);
    g.FillPolygon(&amber,chevron,4);
    g.FillPolygon(&shine,facet,3);
    g.DrawPolygon(&bevel,chevron,4);
    const Point glint[] = {{665,12},{681,17},{697,12},{681,22}};
    g.DrawPolygon(&border,glint,4);
    g.FillPolygon(&white,glint,4);
    const Point line[] = {{460,40},{654,40},{650,46},{456,46}};
    g.DrawPolygon(&border,line,4);
    LinearGradientBrush selected(Point(0,39), Point(0,47),Color(0xfffff0bc), Color(gold));
    g.FillPolygon(&selected,line,4);
    if (hud.phase == Phase::Advance)
    {
        Label(g, L"GO", 65, 124, 99, 43, gold, true);
        for (int x : {125, 155})
        {
            const Point p[] = {{x,97},{x+19,97},{x+42,123},{x+11,149},{x-8,149},{x+22,122}};
            Pen shadow(Color(0xff19100b), 5);
            LinearGradientBrush arrow(Point(x,96), Point(x,150), Color(0xfffffaca), Color(gold));
            g.DrawPolygon(&shadow, p, 6);
            g.FillPolygon(&arrow, p, 6);
        }
        SolidBrush track(Color(0xef07111a));
        g.FillRectangle(&track, 9, 158, 184, 8);
        Plate(g,25,174,154,26,gold);
        Label(g,L"RB + RIGHT   RUN",102,187,128,11,gold);
    }
    if (hud.phase == Phase::Clear || hud.phase == Phase::Lost)
    {
        const bool won = hud.phase == Phase::Clear;
        Plate(g, 12, 97, 744, 115, won ? gold : red);
        const bool next = won && hud.arena == Stage::tulip;
        Label(g, !won ? L"GAME OVER" : next ? L"STAGE CLEAR" : L"RUN CLEAR", 384, 153, 642, 56, won ? gold : red, true);
        if (next)
        {
            Plate(g, 27, 220, 714, 41, silver);
            Label(g, L"A   NEXT STAGE", 155, 240, 216, 15, gold);
            Label(g, L"BACK + A   RETRY", 405, 240, 219, 13);
            Label(g, L"START   MENU", 630, 240, 169, 13);
            return g.GetLastStatus() == Ok;
        }
        Plate(g, 151, 220, 466, 41, silver);
        Label(g, L"BACK  +", 225, 240, 91, 13);
        LinearGradientBrush green(Point(0,225), Point(0,255), Color(0xffbaf657), Color(0xff107123));
        Pen ring(Color(0xffcedac7), 1);
        g.FillEllipse(&green, 278, 226, 28, 28);
        g.DrawEllipse(&ring, 278, 226, 28, 28);
        Label(g, L"A", 292, 240, 15, 14);
        Label(g, L"RETRY", 359, 240, 85, 14);
        Label(g, L"START", 470, 240, 75, 13, gold);
        Label(g, L"MENU", 554, 240, 73, 14);
    }
    return g.GetLastStatus() == Ok;
}
}

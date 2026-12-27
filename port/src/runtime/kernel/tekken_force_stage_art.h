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

// A single pickup sprite is shared by both positions. Keep its outline and
// highlights readable against the bright outdoor stages and the dark fortress.
inline void Drumstick(Graphics& g)
{
    Pen edge(Color(0xff2b1005), 5.f);
    edge.SetLineJoin(LineJoinRound);
    SolidBrush bone(Color(0xfffff3cc)), glint(Color(0xffffda74));
    GraphicsPath stem;
    stem.AddLine(413, 34, 401, 43);
    stem.AddBezier(401,43, 393,40, 390,51, 398,52);
    stem.AddBezier(398,52, 399,61, 410,57, 407,50);
    stem.AddLine(407,50, 419,40);
    stem.CloseFigure();
    g.DrawPath(&edge, &stem);
    g.FillPath(&bone, &stem);
    GraphicsPath roast;
    roast.AddBezier(405,39, 400,29, 411,8, 426,8);
    roast.AddBezier(426,8, 443,8, 449,28, 435,39);
    roast.AddBezier(435,39, 428,45, 411,50, 405,39);
    roast.CloseFigure();
    LinearGradientBrush glaze(Point(416,9),Point(432,42),Color(0xffffb938),Color(0xffb3360b));
    g.DrawPath(&edge, &roast);
    g.FillPath(&glaze, &roast);
    Pen shine(Color(0xffffe492), 4.f);
    g.DrawArc(&shine,411,14,30,34,195,70);
    g.FillEllipse(&glint,412,32,4,4);
    g.FillEllipse(&glint,428,17,5,4);
}

// Four independent strips in unused gameplay atlas space. Drawing a
// different rank never triggers a texture upload or accesses the guest.
inline void RankBadges(Graphics& g)
{
    constexpr ARGB colors[] = {silver,ice,gold,red};
    static_assert(std::size(classic::soldierNames) == std::size(colors));
    for (unsigned rank=0; rank<std::size(colors); ++rank)
    {
        const int x = 192*rank;
        const auto color = colors[rank];
        Plate(g,float(x+4),214,184,26,color);
        SolidBrush stripe{Color(color)};
        for (unsigned i=0;i<=rank;++i)
        {
            const int at=x+int(i)*7+17;
            const Point p[]={{at,233},{at+5,221},{at+10,221},{at+5,233}};
            g.FillPolygon(&stripe,p,4);
        }
        const std::string_view label = classic::soldierNames[rank];
        const std::wstring name(label.begin(),label.end());
        Label(g,name.c_str(),float(x+89),226,79,13,color);
        wchar_t reward[12];
        std::swprintf(reward,12,L"+%ds",classic::koSeconds[rank]);
        Label(g,reward,float(x+154),226,33,11,gold);
    }
}

// Three brass keys under the stage banner. A dark outline identifies
// an empty slot without implying another reward after Underground.
inline void KeyRing(Graphics& g, unsigned count, int x, int y)
{
    for (unsigned i=0; i<3; ++i)
    {
        const int a=x+int(i)*34;
        Pen outline(Color(0xff080d17),6.f);
        Pen metal(Color(i<count ? gold : 0xff8c9ba4),3.f);
        for (auto* pen : {&outline,&metal})
        {
            g.DrawEllipse(pen,a,y,10,10);
            g.DrawLine(pen,a+10,y+5,a+25,y+5);
            g.DrawLine(pen,a+19,y+5,a+19,y+9);
            g.DrawLine(pen,a+24,y+5,a+24,y+10);
        }
    }
}

inline void Result(Graphics& g, const StageHud& hud)
{
    const bool won = hud.phase == Phase::Clear;
    const bool ready = hud.resultStep == 3;
    const auto accent = won ? gold : red;
    const auto title = !won ? (hud.timedOut ? L"TIME OUT" : L"GAME OVER") :
        hud.chapter == 4 ? L"UNDERGROUND CLEAR" : hud.chapter == 3 && !hud.next && ready ?
        L"RUN CLEAR" : L"STAGE CLEAR";
    Plate(g, 10, 87, 748, 139, accent);
    Label(g, title, 384, 121, 650, 39, accent, true);
    wchar_t value[64];
    if (won)
    {
        if (hud.resultStep >= 1)
        {
            std::swprintf(value, 64, L"STAGE  +%d", classic::stageBonus[hud.chapter]);
            Label(g, value, 149, 170, 200, 15, gold);
        }
        if (hud.resultStep >= 2)
        {
            std::swprintf(value, 64, L"LIFE  +%u", hud.lifeBonus);
            Label(g, value, 384, 170, 200, 15, gold);
        }
        if (ready)
        {
            std::swprintf(value, 64, L"TIME  +%u SEC", hud.timeBonus);
            Label(g, value, 619, 170, 197, 15, gold);
        }
    }
    else
    {
        std::swprintf(value, 64, L"K.O.   %u        SCORE   %08u", hud.defeated, hud.score);
        Label(g, value, 384, 170, 460, 17);
    }
    if (won)
    {
        std::swprintf(value, 64, L"SCORE   %08u", hud.score);
        Label(g, value, 193, 204, 230, 14);
        std::swprintf(value, 64, L"TIME   %02u", hud.seconds);
        const auto note = hud.saveFailed ? L"PROGRESS COULD NOT BE SAVED" :
            hud.chapter == 4 ? L"DR. BOSCONOVITCH DEFEATED" :
            hud.chapter != 3 || !ready ? value :
            hud.next ? L"THE UNDERGROUND IS OPEN" :
            hud.keys == 3 ? L"3 KEYS   /   CLEAR AGAIN FOR UNDERGROUND" :
            hud.keys == 2 ? L"SECOND KEY    /    2 OF 3" :
            hud.keys == 1 ? L"FIRST KEY    /    1 OF 3" : value;
        Label(g, note, 513, 204, 355, 13, hud.saveFailed ? red : ice);
    }
    else Label(g, L"RETRY FROM THE START OF THIS STAGE", 384, 204, 540, 13, ice);
    Plate(g, 42, 234, 684, 42, silver);
    if (hud.next) Label(g, L"A   NEXT STAGE", 166, 255, 191, 14, gold);
    else if (won && !ready) Label(g, L"BONUS", 166, 255, 160, 14, gold);
    Label(g, L"BACK + A   RETRY", hud.next || (won && !ready) ? 397.f : 259.f, 255, 202, 13);
    Label(g, L"START   MENU", hud.next || (won && !ready) ? 612.f : 505.f, 255, 158, 13, ice);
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
    wchar_t value[64];
    const std::string_view stageName = classic::stageNames[hud.chapter];
    const std::wstring stage(stageName.begin(), stageName.end());
    const std::wstring number = hud.chapter == 4 ? L"EXTRA" : L"STAGE  " + std::to_wstring(hud.chapter + 1);
    const std::wstring heading = number + L"   /   " + stage;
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
        Label(g,heading.c_str(),172,150,274,15);
        Label(g,levels[unsigned(hud.difficulty)],172,183,196,16,gold);
        std::swprintf(value,64,L"KEYS   %u / 3",hud.keys);
        Label(g, hud.saveFailed ? L"SAVE FAILED" : hud.keys >= 4 ? L"UNDERGROUND CLEAR" : value,
              172,214,255,13,hud.saveFailed ? red : silver);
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
        Label(g, number.c_str(), 384, 124, 400, 18, gold);
        KeyRing(g,hud.keys,579,118);
        Label(g, stage.c_str(), 384, 173, 586, 43, ice, true);
        Plate(g, 151, 220, 466, 41, silver);
        Label(g, L"LOADING", 267, 240, 176, 15);
        std::swprintf(value, 64, L"SCORE   %08u", hud.score);
        Label(g, value, 492, 240, 210, 15, gold);
        return g.GetLastStatus() == Ok;
    }
    if (hud.phase == Phase::Clear || hud.phase == Phase::Lost)
    {
        Result(g, hud);
        return g.GetLastStatus() == Ok;
    }

    // Right-hand score and stage panel. The boss row takes the place of the
    // stage heading during a duel. Keep the score visible for the entire run.
    Plate(g, 6, 5, 366, 34, hud.bossFight ? red : ice);
    if (hud.bossFight)
    {
        Label(g, L"BOSS", 61, 22, 73, 16, red);
        const std::wstring name(hud.boss.begin(), hud.boss.end());
        Label(g, name.empty() ? L"CHALLENGER" : name.c_str(), 230, 22, 235, 16);
    }
    else Label(g, heading.c_str(), 189, 22, 323, 15, ice);
    Plate(g, 15, 37, 116, 29, ice);
    std::swprintf(value, 64, L"K.O.  %02u", hud.defeated);
    Label(g, value, 73, 52, 88, 13, ice);
    Plate(g, 141, 37, 221, 29, gold);
    Label(g, L"SCORE", 192, 52, 69, 11, gold);
    std::swprintf(value, 64, L"%08u", hud.score);
    Label(g, value, 288, 52, 109, 13);

    // Timer and transient rewards use independent atlas regions. Their
    // positions never affect the artwork cache.
    std::swprintf(value, 64, L"%02u", hud.seconds);
    Label(g, value, 318, 121, 136, 54, hud.seconds <= 10 ? red : gold, true);
    if (hud.timeGain)
    {
        std::swprintf(value, 64, L"+%u SEC", hud.timeGain);
        Label(g, value, 318, 175, 144, 18, ice, true);
    }
    Drumstick(g);
    RankBadges(g);
    KeyRing(g,hud.keys,12,262);
    Label(g,L"CHICKEN!",536,113,212,23,gold,true);
    SolidBrush white(Color(0xffffffff)), progress{Color(gold)};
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
    else if (!hud.bossFight)
    {
        Plate(g, 438, 150, 296, 35, hud.movingFight ? gold : ice);
        Label(g, hud.movingFight ? L"KEEP MOVING RIGHT  >>" : L"DEFEAT THE ENEMIES",
              586, 167, 249, 14, hud.movingFight ? gold : ice);
        SolidBrush track(Color(0xef07111a));
        g.FillRectangle(&track,494,189,184,8);
    }
    return g.GetLastStatus() == Ok;
}
}

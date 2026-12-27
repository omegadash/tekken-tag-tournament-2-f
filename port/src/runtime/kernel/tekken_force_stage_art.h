#pragma once
#include "tekken_force_stage_hud.h"
#include <objidl.h>
#include <gdiplus.h>
#include <cwchar>
#include <initializer_list>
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
        // Under-foot half arcs share the gauge palette and one-to-four
        // stripes. Leave the boot contact area and the back half clear.
        const int mid = 128 + 128*int(rank) + 56;
        Pen rim{Color(0xc00b111d),5.f}, inlay{Color((color & 0xffffffu) | 0xe0000000u),2.f};
        for (int angle : {6,114})
        {
            g.DrawArc(&rim,mid-50,243,100,26,REAL(angle),60.f);
            g.DrawArc(&inlay,mid-50,243,100,26,REAL(angle),60.f);
        }
        SolidBrush enamel{Color(color)};
        Pen edge{Color(0xe0090e16),2.5f};
        for (int i=0;i<=int(rank);++i)
        {
            const int at = mid - 3*int(rank) + i*6 - 3;
            const Point pip[]={{at,272},{at+3,265},{at+7,265},{at+4,272}};
            g.DrawPolygon(&edge,pip,4);
            g.FillPolygon(&enamel,pip,4);
        }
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

// Loading and results share the display crop y=80..287. Only paint the
// clipped title area, leaving tally columns, key markers and prompts clear.
struct StageLight
{
    ARGB zenith, horizon, ridge, accent;
};
inline constexpr StageLight chapterLights[] = {
    {0xff111b45,0xff468acc,0xff203761,0xff70d9ff}, // Backstreets
    {0xff481b35,0xfff08c3b,0xff963930,0xffffbd59}, // Badlands
    {0xff120b36,0xff9f73d6,0xff472c74,0xffc5a1ff}, // Darkness
    {0xff2f0a21,0xffed5940,0xff822235,0xffff8260}, // Fortress
    {0xff041c2c,0xff229c94,0xff125466,0xff62f3d8}, // Underground
};
static_assert(std::size(chapterLights) == std::size(classic::stageNames));

// Original vector vignettes in a shared 720 by 80 design space. The
// chapter index also distinguishes fights sharing a host arena.
inline void Skyline(Graphics& g, int chapter, bool loading)
{
    const auto saved = g.Save();
    g.TranslateTransform(loading ? 52.f : 10.f, loading ? 99.f : 89.f);
    const float sx = (loading ? 664.f : 748.f)/720.f, sy = (loading ? 106.f : 65.f)/80.f;
    g.ScaleTransform(sx,sy);
    const Point border[] = {{13,0},{717,0},{707,80},{loading ? 2 : 7,80}};
    GraphicsPath panel;
    panel.AddPolygon(border,4);
    g.SetClip(&panel,CombineModeIntersect);
    const auto& light = chapterLights[chapter];
    LinearGradientBrush sky(Point(0,0),Point(0,80),Color(light.zenith),Color(light.horizon));
    g.FillRectangle(&sky,0,0,720,80);
    SolidBrush land{Color(light.ridge)}, ink{Color(0xff060c1b)}, lamp{Color(light.accent)};
    Pen edge(Color(0xff050a16),2.f), gleam(Color(light.accent),1.5f);
    const auto shape = [&](Brush& brush, std::initializer_list<Point> points) {
        g.FillPolygon(&brush,points.begin(),int(points.size()));
    };
    const auto disc = [&](int x, int y, int radius) {
        SolidBrush halo{Color(0x1d000000u | (light.accent & 0xffffffu))};
        for (int r : {radius+17,radius+10,radius+5})
        {
            const int h = int(r*sx/sy + .5f);
            g.FillEllipse(&halo,x-r,y-h,2*r,2*h);
        }
        const int h = int(radius*sx/sy + .5f);
        g.FillEllipse(&lamp,x-radius,y-h,2*radius,2*h);
    };

    if (chapter == 0)
    {
        disc(104,19,14);
        // Apartment blocks, staggered lights and a sagging tram line.
        for (int i=0;i<24;++i)
        {
            const int x=30*i, y=14+(17*i+9)%37;
            g.FillRectangle(&land,x,y,28,80-y);
            if (i%3==0) g.FillRectangle(&land,x+8,y-5,12,5);
        }
        SolidBrush window{Color(0xffe9c08a)};
        for (int i=0;i<16;++i)
        {
            const int x=45*i, y=28+(13*i+2)%33;
            g.FillRectangle(&ink,x,y,44,80-y);
            for (int row=0;row<4;++row)
                for (int col=0;col<5;++col)
                    if ((i+3*row+col*col)%5<2)
                        g.FillRectangle(&window,x+5+7*col,y+6+8*row,4,3);
        }
        for (int x : {61,656})
        {
            g.FillRectangle(&ink,x,5,4,75);
            g.FillRectangle(&ink,x-10,11,24,3);
            g.DrawBezier(&edge,x-178,-5,x-123,17,x-42,32,x,13);
            g.DrawBezier(&edge,x,12,x+64,32,x+123,22,x+174,-4);
        }
    }
    else if (chapter == 1)
    {
        disc(92,36,22);
        shape(land,{{0,44},{89,50},{144,35},{173,32},{180,15},{224,15},{232,33},
                    {306,53},{466,43},{562,51},{634,28},{665,24},{720,51},{720,80},{0,80}});
        // Stepped mesas separated by the low pass.
        shape(ink,{{0,16},{47,16},{51,38},{62,40},{69,56},{119,65},{190,60},
                   {394,76},{540,58},{566,49},{574,33},{590,32},{596,11},{645,11},
                   {650,23},{666,26},{672,53},{720,40},{720,80},{0,80}});
        g.DrawLine(&gleam,596,11,644,11);
        g.DrawLine(&gleam,575,33,590,33);
    }
    else if (chapter == 2)
    {
        disc(109,42,17);
        for (int i=0;i<19;++i)
        {
            const int x=i*39, high=19+(i*17)%33, low=59+(i*7)%16;
            shape(land,{{x-15,80},{x+17,high},{x+24,low},{x+43,80}});
            shape(ink,{{x-8,0},{x+12,9},{x+15,high-13},{x+20,12},{x+39,6},{x+49,0}});
            shape(ink,{{x-12,80},{x,low},{x+8,low-3},{x+15,high},{x+22,low},{x+46,80}});
            g.DrawLine(&gleam,x+10,low-5,x+15,high);
        }
    }
    else if (chapter == 3)
    {
        disc(100,33,24);
        shape(land,{{0,37},{122,57},{184,21},{290,57},{408,40},{529,52},
                    {617,31},{720,43},{720,80},{0,80}});
        for (int x : {58,635})
        {
            g.FillRectangle(&ink,x-23,35,46,45);
            g.DrawLine(&edge,x,5,x,25);
            for (int tier=0;tier<3;++tier)
            {
                const int y=12+tier*15, r=29+tier*6;
                shape(ink,{{x-r,y+8},{x-15,y+6},{x,y},{x+15,y+6},{x+r,y+8},
                           {x+r-5,y+13},{x-r+5,y+13}});
                g.FillRectangle(&ink,x-15,y+11,30,10);
                for (int w : {-9,-2,5}) g.FillRectangle(&lamp,x+w,y+14,3,4);
            }
        }
        shape(ink,{{0,62},{144,53},{226,66},{481,75},{624,54},{720,52},{720,80},{0,80}});
    }
    else
    {
        // Recessed machinery and the illuminated ribs of a pair of vaults.
        for (int x : {82,638})
        {
            disc(x,55,25);
            for (int r : {48,40,30})
            {
                Pen pipe(Color(light.ridge),6.f);
                g.DrawEllipse(&pipe,x-r,55-r,2*r,2*r);
                g.DrawArc(&gleam,x-r,55-r,2*r,2*r,202,102);
            }
            for (int i=-2;i<=2;++i) g.FillRectangle(&ink,x-28,53+9*i,56,4);
            for (int a : {x-64,x+49})
            {
                g.FillRectangle(&ink,a,0,15,80);
                g.FillRectangle(&lamp,a+5,15,3,29);
            }
        }
        g.FillRectangle(&ink,0,66,720,14);
    }
    // Preserve the bright edges. Reduce contrast behind the title text
    // and fade the lower contour into the existing dark score plate.
    LinearGradientBrush left(Point(65,0),Point(270,0),Color(0x00050b19),Color(0xcf050b19));
    LinearGradientBrush right(Point(450,0),Point(655,0),Color(0xcf050b19),Color(0x00050b19));
    SolidBrush center{Color(0xcf050b19)};
    g.FillRectangle(&left,65,0,205,80);
    g.FillRectangle(&center,270,0,180,80);
    g.FillRectangle(&right,450,0,205,80);
    LinearGradientBrush shade(Point(0,50),Point(0,80),Color(0x00030b14),Color(0xff030b14));
    g.FillRectangle(&shade,0,50,720,30);
    if (loading)
    {
        // A dark recess protects all three key outlines on bright skies.
        SolidBrush recess{Color(0xbd040916)};
        shape(recess,{{566,9},{682,9},{678,28},{562,28}});
    }
    g.Restore(saved);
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
    Skyline(g,hud.chapter,false);
    Label(g, title, 384, 121, 650, 39, accent, true);
    wchar_t value[64];
    if (won)
    {
        // A small gold strip above the displayed crop supplies all three
        // tally bars. Advancing them does not re-rasterize the panel.
        SolidBrush bar{Color(gold)}, track{Color(0xff324352)};
        g.FillRectangle(&bar,32,20,204,4);
        constexpr const wchar_t* pending[] = {L"STAGE",L"LIFE",L"TIME"};
        for (unsigned i=0; i<3; ++i)
        {
            const int cx = 149 + 235*int(i);
            g.FillRectangle(&track,cx-102,185,204,4);
            if (hud.resultStep <= i) Label(g,pending[i],float(cx),170,164,13,silver);
        }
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
            Label(g, hud.seconds == 99 && !hud.timeBonus ? L"MAX TIME" : value,
                  619, 170, 197, 15, gold);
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
    Plate(g, 42, 234, 684, 42, chapterLights[hud.chapter].accent);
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
        const auto light = chapterLights[hud.chapter].accent;
        Plate(g, 52, 97, 664, 115, light);
        Skyline(g,hud.chapter,true);
        Label(g, number.c_str(), 384, 124, 400, 18, gold);
        KeyRing(g,hud.keys,579,118);
        Label(g, stage.c_str(), 384, 173, 586, 43, light, true);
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
    const auto chapterColor = chapterLights[hud.chapter].accent;
    Plate(g, 6, 5, 366, 34, hud.bossFight ? red : chapterColor);
    if (hud.bossFight)
    {
        Label(g, L"BOSS", 61, 22, 73, 16, red);
        const std::wstring name(hud.boss.begin(), hud.boss.end());
        Label(g, name.empty() ? L"CHALLENGER" : name.c_str(), 230, 22, 235, 16);
    }
    else Label(g, heading.c_str(), 189, 22, 323, 15, chapterColor);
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
        Label(g, hud.clockFull ? L"MAX TIME" : value, 318, 175, 144, 18, ice, true);
    }
    Drumstick(g);
    RankBadges(g);
    KeyRing(g,hud.keys,12,262);
    Label(g,L"CHICKEN!",536,113,212,23,gold,true);
    SolidBrush white(Color(0xffffffff)), progress{Color(gold)};
    g.FillRectangle(&progress, 456, 20, 180, 4);
    // One segment per remaining second, immediately below the digits.
    // The render pass crops a single cached strip on each clock tick.
    SolidBrush recess{Color(0xdf050913)}, warning{Color(red)};
    g.FillRectangle(&recess,456,65,164,8);
    for (int i=0;i<10;++i) g.FillRectangle(&warning,458+i*16,57,14,4);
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
    else if (hud.unlocked || !hud.bossFight)
    {
        const auto color = hud.unlocked ? ice : hud.movingFight ? gold : chapterColor;
        Plate(g, 438, 150, 296, 35, color);
        Label(g, hud.unlocked ? L"RB   LOCK ON" :
              hud.movingFight ? L"KEEP MOVING RIGHT  >>" : L"DEFEAT THE ENEMIES",
              586, 167, 249, 14, color);
        if (hud.bossFight) return g.GetLastStatus() == Ok;
        SolidBrush track(Color(0xef07111a));
        g.FillRectangle(&track,494,189,184,8);
    }
    return g.GetLastStatus() == Ok;
}
}

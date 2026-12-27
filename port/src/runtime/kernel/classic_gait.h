#pragma once
#include <cmath>
#include <string_view>

namespace tekken_force::classic {

// TU3's 00L/R entries can branch straight to an evasive step on
// neutral. Use the walking cycle and allow its ordinary neutral exit.
inline constexpr unsigned walkLeft = 3457, walkRight = 3463;
inline constexpr unsigned finishLeft = 3468, finishRight = 3469;

constexpr unsigned SideWalkClip(unsigned move, unsigned table)
{
    if (!table || move < table || (move-table)%112) return 0;
    const unsigned index = (move-table)/112;
    if (index == walkLeft || index == finishLeft) return walkLeft;
    if (index == walkRight || index == finishRight) return walkRight;
    return 0;
}

// CPU 2 can have a stationary tick between consecutive sidesteps.
// Keep the current cycle for that tick only, never through a decision.
constexpr bool HoldSideWalk(unsigned move, unsigned table, bool decision, bool previousTick)
{
    return previousTick && !decision && SideWalkClip(move,table);
}

// Positive depth points towards the camera. For a soldier facing
// screen right that is its right hand. Use the actual path across
// the facing line, so reversing sides also reverses the animation.
inline unsigned SideWalk(int rank, float x, float z, float toX, float toZ, unsigned current)
{
    if (rank < 0 || rank > 3) return 0;
    const float speed = std::hypot(x,z), range = std::hypot(toX,toZ);
    if (speed < 1.f || range < 1.f) return 0;
    const float lateral = (toX*z-toZ*x)/(speed*range);
    const unsigned side = lateral > 0.f ? walkRight : walkLeft;
    // Straight approaches dominate the first ranks. The later pair
    // circles while closing, so recognise a more diagonal flank.
    constexpr float threshold[] = {.94f,.89f,.82f,.77f};
    return std::abs(lateral) >= threshold[rank] - (current == side ? .10f : 0.f) ? side : 0;
}

template<class Word, class Half, class Name>
bool SideWalkBank(unsigned actor, Word word, Half half, Name name)
{
    const auto id = word(actor+88), bank = word(actor+136), active = word(actor+272);
    if ((id != 98 && id != 99) || !bank || !active || half(bank+138) != 1438) return false;
    const auto moves = word(bank+416);
    if (!moves || word(bank+420) != 3577 || word(active+420) <= finishRight ||
        word(active+416) != moves) return false;
    const auto valid = [&](unsigned index, unsigned next, std::string_view label) {
        const auto row = moves + index*112;
        return word(row+8) && half(row+48) == next && word(row+60) <= 0xffff &&
               !word(row+100) && !word(row+104) && std::string_view(name(row)) == label;
    };
    return valid(walkLeft,walkLeft,"sWALK_01L") && valid(walkRight,walkRight,"sWALK_01R") &&
           valid(finishLeft,0x8001,"sWALK_02L") && valid(finishRight,0x8001,"sWALK_02R");
}

} // namespace tekken_force::classic

#pragma once
#include "tekken_force_difficulty.h"

namespace tekken_force {
enum class PauseAction { RetryRun, RetryStage, CharacterSelect, ChangeDifficulty, Exit, Resume, None };

struct PauseMenu
{
    int row = 0;
    bool editing = false;
    bool armed = false;
    DifficultyMenu picker;

    PauseAction Sample(uint16_t buttons, Difficulty current)
    {
        const bool cancel = buttons & 0x2010; // B or Start
        const bool confirm = buttons & 0x1000;
        const bool up = buttons & 1, down = buttons & 2;
        if (!(buttons & 0x301f)) armed = true;
        if (editing && !cancel)
        {
            if (picker.Sample(buttons)) return PauseAction::ChangeDifficulty;
            return PauseAction::None;
        }
        if (!armed || !(buttons & 0x301f)) return PauseAction::None;
        armed = false;
        if (cancel)
        {
            if (!editing || (buttons & 0x10)) return PauseAction::Resume;
            editing = false;
        }
        else if (up != down && !confirm)
            row = (row + (up ? 4 : 1)) % 5;
        else if (confirm && !(buttons & 15))
        {
            const auto action = PauseAction(row);
            if (action != PauseAction::ChangeDifficulty) return action;
            picker = {current, false};
            editing = true;
        }
        return PauseAction::None;
    }
};
}

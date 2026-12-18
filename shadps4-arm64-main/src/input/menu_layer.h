// SPDX-FileCopyrightText: Copyright 2026 shadPS4 Emulator Project
// SPDX-License-Identifier: GPL-2.0-or-later
// After the menu-button layer of jshodanVR's revive-psvr1-statik (input/vr_gamepad_layer.h).

#pragma once

namespace Input {

/// The headset's controllers have fewer buttons than a gamepad, and Statik uses all of a
/// gamepad's. Their menu button makes up for it: tapped, it is OPTIONS; held, it turns the
/// left stick into the D-pad and the right one into a finger on the touchpad, for as long as
/// it is held. A press that was used that way is no OPTIONS when it ends.
///
/// Times are in seconds of any one steady clock.
class MenuLayer {
public:
    /// How long a tap holds OPTIONS down: long enough for a title that looks at the
    /// controller only now and then to see it.
    static constexpr double OptionsTime = 0.15;

    struct State {
        /// The sticks are the D-pad and the finger.
        bool held;
        /// OPTIONS is down.
        bool options;
    };

    /// `menu`: the menu button is down. `used`: a stick pushed, or one pressed in.
    State Update(double now, bool menu, bool used) {
        if (menu) {
            if (!down) {
                down = true;
                used_while_down = false;
            }
            used_while_down = used_while_down || used;
        } else if (down) {
            down = false;
            if (!used_while_down) {
                options_until = now + OptionsTime;
            }
        }
        return {down, now < options_until};
    }

    void Reset() {
        down = false;
        used_while_down = false;
        options_until = -1.0;
    }

private:
    bool down{};
    bool used_while_down{};
    double options_until{-1.0};
};

} // namespace Input

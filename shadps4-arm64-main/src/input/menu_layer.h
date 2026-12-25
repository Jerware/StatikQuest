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
/// What the headset is connected with may keep the menu button for itself: Virtual Desktop
/// opens its own menu when it is held for a second or two. So the left stick pressed in
/// together with A is the menu button too.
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
        /// The left stick pressed in and A are not themselves: they are the menu button, or
        /// were until one of them was let go and the other is still to follow.
        bool chord;
    };

    /// `menu`: the menu button is down. `stick_in`, `a`: the left stick is pressed in, A is
    /// down. `used`: a stick pushed, or the right one pressed in.
    State Update(double now, bool menu, bool stick_in, bool a, bool used) {
        if (stick_in && a) {
            chord = true;
        } else if (!stick_in && !a) {
            chord = false;
        }
        used = used || (stick_in && !chord);
        if (menu || (stick_in && a)) {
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
        return {down, now < options_until, chord};
    }

    void Reset() {
        chord = false;
        down = false;
        used_while_down = false;
        options_until = -1.0;
    }

private:
    bool chord{};
    bool down{};
    bool used_while_down{};
    double options_until{-1.0};
};

} // namespace Input

// Tries Input::MenuLayer (shadps4-arm64-main/src/input/menu_layer.h): the headset's menu
// button, tapped, is OPTIONS; held, it makes the sticks the D-pad and the touchpad.
//   source tools/env-win.sh
//   clang-cl /std:c++latest /EHsc -fuse-ld=lld /I shadps4-arm64-main/src \
//       tools/tests/menu_layer_test.cpp /Fe:build/menu_layer_test.exe
#include <cstdio>

#include "input/menu_layer.h"

static int failed = 0;

static void Check(const char* what, bool got, bool want) {
    if (got == want) {
        std::printf("ok    %s\n", what);
    } else {
        ++failed;
        std::printf("FAIL  %s: got %d, want %d\n", what, got, want);
    }
}

/// Frames of the headset from `from` to `to` seconds, 90 a second. Whether OPTIONS was down in
/// any of them.
static bool Frames(Input::MenuLayer& layer, double from, double to, bool menu, bool used) {
    bool options = false;
    for (double t = from; t < to; t += 1.0 / 90.0) {
        options = layer.Update(t, menu, false, false, used).options || options;
    }
    return options;
}

int main() {
    {
        Input::MenuLayer layer;
        Check("at rest: nothing held", layer.Update(0.0, false, false, false, false).held, false);
        Check("at rest: no OPTIONS", layer.Update(0.0, false, false, false, false).options, false);
        const auto down = layer.Update(1.0, true, false, false, false);
        Check("the button down: the sticks change", down.held, true);
        Check("but OPTIONS waits for the button to come up", down.options, false);
        const auto up = layer.Update(1.2, false, false, false, false);
        Check("a tap: OPTIONS when it comes up", up.options, true);
        Check("and the sticks are sticks again", up.held, false);
        Check("OPTIONS stays down long enough to be seen",
              layer.Update(1.2 + Input::MenuLayer::OptionsTime - 0.01, false, false, false, false)
                  .options,
              true);
        Check("and then comes up",
              layer.Update(1.2 + Input::MenuLayer::OptionsTime + 0.01, false, false, false, false)
                  .options,
              false);
    }
    {
        Input::MenuLayer layer;
        layer.Update(0.0, true, false, false, false);
        Check("held while a stick is used: no OPTIONS",
              Frames(layer, 0.0, 2.0, true, true) || Frames(layer, 2.0, 3.0, false, false), false);
        Check("the next tap is OPTIONS again",
              (layer.Update(4.0, true, false, false, false), Frames(layer, 4.1, 4.3, false, false)),
              true);
    }
    {
        Input::MenuLayer layer;
        Check("held long without a stick: still OPTIONS when it comes up",
              Frames(layer, 0.0, 3.0, true, false) || Frames(layer, 3.0, 3.2, false, false), true);
    }
    {
        Input::MenuLayer layer;
        layer.Update(0.0, true, false, false, false);
        layer.Reset();
        Check("Reset: nothing held", layer.Update(0.1, false, false, false, false).held, false);
        Check("and the press it cut short is no OPTIONS",
              layer.Update(0.1, false, false, false, false).options, false);
    }
    {
        // The left stick pressed in and A, for a menu button that is not free.
        Input::MenuLayer layer;
        const auto first = layer.Update(0.0, false, true, false, false);
        Check("the left stick alone is itself", first.chord || first.held, false);
        const auto both = layer.Update(0.1, false, true, true, false);
        Check("with A it is the menu button", both.held && both.chord, true);
        const auto one = layer.Update(0.2, false, true, false, false);
        Check("A let go: a tap, OPTIONS", one.options, true);
        Check("and the stick is not L3 yet", one.chord && !one.held, true);
        Check("both let go: they are themselves again",
              layer.Update(0.3, false, false, false, false).chord, false);
        Check("A alone is itself", layer.Update(1.0, false, false, true, false).chord, false);
    }
    {
        Input::MenuLayer layer;
        layer.Update(0.0, false, true, true, false);
        layer.Update(0.1, false, true, true, true);
        Check("the two held while a stick is used: no OPTIONS",
              layer.Update(0.2, false, false, false, false).options, false);
        layer.Update(1.0, true, false, false, false);
        layer.Update(1.1, true, true, false, false);
        Check("the menu button held while the left stick is pressed in: no OPTIONS either",
              layer.Update(1.2, false, false, false, false).options, false);
    }
    std::printf("failed: %d\n", failed);
    return failed == 0 ? 0 : 1;
}

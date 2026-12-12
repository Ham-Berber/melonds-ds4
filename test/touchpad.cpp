// SPDX-License-Identifier: GPL-3.0-or-later
// Link with the core objects in place of the shared module. No BIOS or game needed.
#include "config/config.hpp"
#include "environment.hpp"
#include "input/input.hpp"
#include "screenlayout.hpp"
#undef NDEBUG
#include <cassert>
#include <cstdio>

using namespace MelonDsDs;
static bool paired = true, contact = false, pressure = false;
static int x, y, height, stick;
static bool environment(unsigned cmd, void* data) {
    if (cmd == (RETRO_ENVIRONMENT_PRIVATE | 0x4453))
        return paired && *static_cast<unsigned*>(data) == 1;
    if (cmd == RETRO_ENVIRONMENT_GET_CORE_OPTIONS_VERSION) {
        *static_cast<unsigned*>(data) = 2;
        return true;
    }
    return cmd == RETRO_ENVIRONMENT_SET_CORE_OPTIONS_V2;
}
static int16_t state(unsigned, unsigned device, unsigned, unsigned id) {
    if (device == 7) {
        assert(paired);
        if (id == 0x4453) return height;
        return id == 0 ? x : id == 1 ? y : contact;
    }
    if (device == RETRO_DEVICE_ANALOG) return stick;
    if (device == RETRO_DEVICE_JOYPAD && pressure)
        return id == RETRO_DEVICE_ID_JOYPAD_MASK ? (1 << RETRO_DEVICE_ID_JOYPAD_R2) : id == RETRO_DEVICE_ID_JOYPAD_R2;
    return 0;
}
int main() {
    retro_set_environment(environment);
    retro_set_input_state(state);
    assert(retro::touch_pad_remaps());
    ScreenLayoutData layout{};
    CoreConfig cfg{};
    cfg.SetCursorTimeout(3);
    for (auto mode : {TouchMode::Pointer, TouchMode::Auto}) {
        InputState in{};
        cfg.SetTouchMode(mode);
        cfg.SetCursorMode(CursorMode::FingerContact);
        cfg.SetPreserveTouchPadAspect(false);
        in.SetConfig(cfg);
        auto update = [&]() { in.Update(cfg, layout); };
        contact = true; pressure = false; x = y = 0; stick = 26000;
        update();
        assert(in.CursorVisible() && !in.IsTouching() && in.ConsoleTouchPosition() == glm::ivec2(128,96));
        cfg.SetCursorMode(CursorMode::Touching);
        in.SetConfig(cfg);
        update();
        assert(!in.CursorVisible());
        pressure = true;
        for (int i = 0; i <= 100; ++i) {
            x = -32767 + 65534*i/100; y = -x;
            update();
            assert(in.IsTouching() && in.CursorVisible());
            assert(in.ConsoleTouchPosition() == glm::ivec2((255*i+50)/100,(191*(100-i)+50)/100) ||
                   glm::all(glm::lessThanEqual(glm::abs(in.ConsoleTouchPosition()-glm::ivec2(255*i/100,191*(100-i)/100)),glm::ivec2(1))));
        }
        assert(in.ConsoleTouchPosition() == glm::ivec2(255,0));
        contact = false;
        update();
        assert(!in.IsTouching() && in.TouchReleased());
        update();
        assert(!in.IsTouching() && !in.TouchReleased());
        contact = true; pressure = false; x = 21000; y = 0;
        cfg.SetPreserveTouchPadAspect(true);
        in.SetConfig(cfg);
        height = 920; update(); assert(in.ConsoleTouchPosition().x == 255);
        height = 1070; update(); assert(in.ConsoleTouchPosition().x < 255);
    }
    TouchPadSample p{true,false,32767,-32767,0};
    assert(p.Position(1) == std::make_pair(255,191));
    assert(p.Position(2) == std::make_pair(0,191));
    assert(p.Position(3) == std::make_pair(0,0));
    paired = false;
    retro_set_environment(environment);
    assert(!retro::touch_pad_remaps());
    InputState fallback{};
    fallback.SetConfig(cfg);
    fallback.Update(cfg,layout);
    assert(!fallback.IsTouching());
    puts("Touch pad input tests passed");
}

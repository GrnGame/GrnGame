import "std/wren/all" for Window, Vec2,Exit

class Main {
    static check_(name, ok) {
        __total = __total + 1
        if (ok) {
            __passed = __passed + 1
        } else {
            System.print("  FAIL: %(name)")
        }
    }

    static test_window_apply_() {
        __orig_size = Window.size
        __orig_universe = Window.universe_size
        Window.size = Vec2.new(800, 450)
        Window.universe_size = Vec2.new(320, 180)
        Window.apply_config()

        check_("universe_size applied (immediate)",
            Window.universe_size.x == 320 && Window.universe_size.y == 180)
        check_("size applied (immediate)",
            Window.size.x == 800 && Window.size.y == 450)
    }

    static test_window_verify_() {
        check_("universe_size applied (after frames)",
            Window.universe_size.x == 320 && Window.universe_size.y == 180)
        check_("size applied (after frames)",
            Window.size.x == 800 && Window.size.y == 450)

        Window.size = __orig_size
        Window.universe_size = __orig_universe
        Window.apply_config()
        __done = true
    }

    static on_start() {
        __total = 0
        __passed = 0
        __frame = 0
        __verify_frame = 10
        __done = false

        test_window_apply_()
    }

    static on_update(dt) {
        if (__done) Exit.engine_stop()
        __frame = __frame + 1
        if (__frame == __verify_frame) test_window_verify_()
    }

    static on_fixed_update(dt) {}

    static on_render() {}

    static on_destroy() {
    }
}
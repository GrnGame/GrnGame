import "std/wren/all" for Event, Log,Exit

class Main {
    static check_(name, ok) {
        __total = __total + 1
        if (ok) {
            __passed = __passed + 1
        } else {
            System.print("  FAIL: %(name)")
        }
    }

    static on_pad_connect_(index) {
        __calls = __calls + 1
        __last_index = index
        check_("PadConnect index is Num", index is Num)
        check_("PadConnect index >= 0", index >= 0)
    }

    static test_register_() {
        Event.callback(Event.PadConnect, Fn.new { |index| Main.on_pad_connect_(index) })
        check_("callback registered without error", true)
    }

    static test_verify_() {
        check_("callback was called at least once", __calls > 0)
        __done = true
    }

    static on_start() {
        __total = 0
        __passed = 0
        __frame = 0
        __verify_frame = 300
        __done = false
        __calls = 0
        __last_index = null

        test_register_()
    }

    static on_update(dt) {
        if (__done) Exit.engine_stop()
        __frame = __frame + 1
        if (__frame == __verify_frame) test_verify_()
    }

    static on_fixed_update(dt) {}

    static on_render() {}

    static on_destroy() {
    }
}
import "std/wren/all" for Exit, Vec2, Mouse

class Main {
    static on_start() {
        __frame = 0
        __target = Vec2.new(100, 100)
    }

    static on_update(dt) {
        __frame = __frame + 1

        if (__frame == 10) {
            Mouse.move_mouse(__target)
        }

        if (__frame == 11) {
            var pos = Mouse.mouse_position
            var dx = (pos.x - __target.x).abs
            var dy = (pos.y - __target.y).abs
            var ok = dx <= 2 && dy <= 2

            System.print("target: %(__target) | position: %(pos) | diff: %(dx), %(dy)")
            System.print(ok ? "Mouse test: PASS" : "Mouse test: FAIL")
            Exit.engine_stop()
        }
    }

    static on_fixed_update(dt) {}

    static on_render() {}

    static on_destroy() {}
}
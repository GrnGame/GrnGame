class Main {
    static on_start() {
        System.print("Wren on_start")
    }

    static on_update(dt) {
        System.print("Wren on_update dt=%(dt)")
    }

    static on_fixed_update(dt) {
        System.print("Wren on_fixed_update dt=%(dt)")
    }

    static on_render() {
        System.print("Wren on_render")
    }

    static on_destroy() {
        System.print("Wren on_destroy")
    }
}
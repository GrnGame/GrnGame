import "std/wren/all" for Save,Event

class Main {
    static add_coins(amount) {
        __data["coins"] = __data["coins"] + amount
    }

    static on_start() {
        __path = "saves/slot1.dat"

        if (!Save.exist(__path)) {
            Save.create(__path, {
                "level": 1,
                "coins": 0
            })
        }
        Save.open(__path, 5, 30)
        __data = Save.get(__path)
        Event.callback(Event.Save, Fn.new { |name|         Save.set(name, __data) })
        add_coins(10)
        System.print("Coins : %(__data["coins"])")
    }

    static on_update(dt) {}

    static on_fixed_update(dt) {}

    static on_render() {}

    static on_destroy() {
        Save.save(__path)
        Save.close(__path)
    }
}
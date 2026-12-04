import "std/wren/all" for Save,Event,Keyboard,Exit,Mouse,Pad,Emitter,Vec2

class Fx {
    static make(cap, x, y, once) {
        var e = Emitter.new(cap)
        e.position = Vec2.new(x, y)
        e.local_coords = false
        e.one_shot = once
        e.scale_amount_curve = 1.0
        e.damping = 1.0
        e.gravity = 0
        e.turbulence = 0
        e.turbulence_freq = 1
        e.velocity_variation = 0
        e.lifetime_variation = 0
        e.explosiveness = 0
        return e
    }

    // 💥 Explosion
    static explosion(x, y) {
        var e = Fx.make(70, x, y, true)
        e.lifetime = 0.6
        e.lifetime_variation = 0.25
        e.direction = 0
        e.spread = 6.28
        e.initial_velocity = 160
        e.velocity_variation = 80
        e.damping = 0.93
        e.scale_start = 8
        e.scale_end = 2
        e.color_start = 1
        e.color_end = 5
        e.alpha_start = 255
        e.alpha_end = 0
        e.spawn_radius = 4
        return e
    }

    // 🔥 Feu (continu)
    static fire(x, y) {
        var e = Fx.make(120, x, y, false)
        e.lifetime = 0.8
        e.lifetime_variation = 0.3
        e.direction = -1.57
        e.spread = 0.5
        e.initial_velocity = 40
        e.velocity_variation = 15
        e.gravity = -30
        e.damping = 0.98
        e.turbulence = 60
        e.turbulence_freq = 8
        e.scale_start = 6
        e.scale_end = 1
        e.color_start = 2
        e.color_end = 5
        e.alpha_start = 255
        e.alpha_end = 0
        e.spawn_radius = 5
        return e
    }

    // 🌫️ Fumée (continu)
    static smoke(x, y) {
        var e = Fx.make(80, x, y, false)
        e.lifetime = 2.0
        e.lifetime_variation = 0.5
        e.direction = -1.57
        e.spread = 0.6
        e.initial_velocity = 20
        e.gravity = -10
        e.damping = 0.99
        e.turbulence = 30
        e.turbulence_freq = 3
        e.scale_start = 4
        e.scale_end = 14
        e.color_start = 6
        e.color_end = 8
        e.alpha_start = 160
        e.alpha_end = 0
        e.spawn_radius = 4
        return e
    }

    // ✨ Étincelles (retombent)
    static sparks(x, y) {
        var e = Fx.make(30, x, y, true)
        e.lifetime = 0.5
        e.lifetime_variation = 0.2
        e.direction = -1.57
        e.spread = 1.0
        e.initial_velocity = 200
        e.velocity_variation = 80
        e.gravity = 300
        e.damping = 0.97
        e.scale_start = 2
        e.scale_end = 1
        e.color_start = 1
        e.color_end = 3
        e.alpha_start = 255
        e.alpha_end = 0
        return e
    }

    // 🔮 Magie (orbe qui scintille)
    static magic(x, y) {
        var e = Fx.make(60, x, y, false)
        e.lifetime = 1.2
        e.lifetime_variation = 0.3
        e.direction = -1.57
        e.spread = 6.28
        e.initial_velocity = 25
        e.gravity = -20
        e.damping = 0.98
        e.turbulence = 40
        e.turbulence_freq = 6
        e.scale_start = 3
        e.scale_end = 1
        e.color_start = 9
        e.color_end = 11
        e.alpha_start = 255
        e.alpha_end = 0
        e.spawn_radius = 12
        return e
    }

    // 💚 Soin (monte en colonne)
    static heal(x, y) {
        var e = Fx.make(40, x, y, false)
        e.lifetime = 1.0
        e.lifetime_variation = 0.2
        e.direction = -1.57
        e.spread = 0.6
        e.initial_velocity = 40
        e.velocity_variation = 10
        e.gravity = -20
        e.damping = 0.99
        e.turbulence = 30
        e.turbulence_freq = 5
        e.scale_start = 3
        e.scale_end = 1
        e.color_start = 13
        e.color_end = 14
        e.alpha_start = 255
        e.alpha_end = 0
        e.spawn_rect_w = Vec2.new(24,2)
        return e
    }

    // ☣️ Poison (bulles)
    static poison(x, y) {
        var e = Fx.make(40, x, y, false)
        e.lifetime = 1.2
        e.lifetime_variation = 0.3
        e.direction = -1.57
        e.spread = 1.0
        e.initial_velocity = 15
        e.gravity = -10
        e.damping = 0.99
        e.turbulence = 40
        e.turbulence_freq = 4
        e.scale_start = 3
        e.scale_end = 8
        e.color_start = 13
        e.color_end = 14
        e.alpha_start = 200
        e.alpha_end = 0
        e.spawn_radius = 6
        return e
    }

    // ⚡ Électricité
    static electric(x, y) {
        var e = Fx.make(25, x, y, true)
        e.lifetime = 0.25
        e.lifetime_variation = 0.1
        e.direction = 0
        e.spread = 6.28
        e.initial_velocity = 220
        e.velocity_variation = 100
        e.damping = 0.85
        e.turbulence = 300
        e.turbulence_freq = 40
        e.scale_start = 2
        e.scale_end = 1
        e.color_start = 9
        e.color_end = 10
        e.alpha_start = 255
        e.alpha_end = 0
        return e
    }

    // ❄️ Neige
    static snow(x, y) {
        var e = Fx.make(80, x, y, false)
        e.lifetime = 3.0
        e.lifetime_variation = 0.5
        e.direction = 1.57
        e.spread = 0.6
        e.initial_velocity = 20
        e.velocity_variation = 10
        e.turbulence = 40
        e.turbulence_freq = 2
        e.scale_start = 2
        e.scale_end = 2
        e.color_start = 9
        e.color_end = 9
        e.alpha_start = 255
        e.alpha_end = 0
        e.spawn_rect= Vec2.new(50,2)
        return e
    }

    // 🩸 Sang
    static blood(x, y) {
        var e = Fx.make(30, x, y, true)
        e.lifetime = 0.7
        e.lifetime_variation = 0.2
        e.direction = -1.57
        e.spread = 2.0
        e.initial_velocity = 150
        e.velocity_variation = 70
        e.gravity = 400
        e.damping = 0.97
        e.scale_start = 3
        e.scale_end = 2
        e.color_start = 4
        e.color_end = 5
        e.alpha_start = 255
        e.alpha_end = 0
        return e
    }

    // 🪙 Pièces / loot
    static coin(x, y) {
        var e = Fx.make(16, x, y, true)
        e.lifetime = 0.7
        e.lifetime_variation = 0.2
        e.direction = -1.57
        e.spread = 1.2
        e.initial_velocity = 120
        e.velocity_variation = 40
        e.gravity = 300
        e.damping = 0.97
        e.scale_start = 3
        e.scale_end = 2
        e.color_start = 1
        e.color_end = 2
        e.alpha_start = 255
        e.alpha_end = 0
        e.spawn_radius = 3
        return e
    }

    // 💨 Poussière (atterrissage)
    static dust(x, y) {
        var e = Fx.make(14, x, y, true)
        e.lifetime = 0.5
        e.lifetime_variation = 0.15
        e.direction = -1.57
        e.spread = 2.4
        e.initial_velocity = 40
        e.velocity_variation = 15
        e.gravity = -5
        e.damping = 0.92
        e.scale_start = 3
        e.scale_end = 8
        e.color_start = 6
        e.color_end = 7
        e.alpha_start = 140
        e.alpha_end = 0
        e.spawn_rect = Vec2.new(10,1)
        return e
    }

    // 👻 Malédiction violette
    static curse(x, y) {
        var e = Fx.make(50, x, y, false)
        e.lifetime = 1.0
        e.lifetime_variation = 0.3
        e.direction = -1.57
        e.spread = 6.28
        e.initial_velocity = 30
        e.velocity_variation = 10
        e.gravity = -15
        e.damping = 0.98
        e.turbulence = 50
        e.turbulence_freq = 7
        e.scale_start = 3
        e.scale_end = 1
        e.color_start = 15
        e.color_end = 15
        e.alpha_start = 255
        e.alpha_end = 0
        e.spawn_radius = 14
        return e
    }
}

class Main {
    static on_start() {
        __timer = 0
        __list = []

        // Grille 4 x 3 : adapte x0, y0 et le pas à ta résolution
        var x0 = 50
        var y0 = 50
        var step = 80

        var makers = [
            Fn.new { |x, y| Fx.explosion(x, y) },
            Fn.new { |x, y| Fx.fire(x, y) },
            Fn.new { |x, y| Fx.smoke(x, y) },
            Fn.new { |x, y| Fx.sparks(x, y) },
            Fn.new { |x, y| Fx.magic(x, y) },
            Fn.new { |x, y| Fx.heal(x, y) },
            Fn.new { |x, y| Fx.poison(x, y) },
            Fn.new { |x, y| Fx.electric(x, y) },
            Fn.new { |x, y| Fx.snow(x, y) },
            Fn.new { |x, y| Fx.blood(x, y) },
            Fn.new { |x, y| Fx.coin(x, y) },
            Fn.new { |x, y| Fx.dust(x, y) }
        ]

        for (i in 0...makers.count) {
            var col = i % 4
            var row = (i / 4).floor
            __list.add(makers[i].call(x0 + col * step, y0 + row * step))
        }
    }

    static on_update(dt) {
        __timer = __timer + dt
        var retrigger = __timer >= 1.5
        if (retrigger) __timer = 0

        for (e in __list) {
            if (retrigger && e.one_shot) e.restart()
            e.update(dt)
        }
    }

    static on_fixed_update(dt) {
    }

    static on_render() {
        for (e in __list) e.render()
    }

    static on_destroy() {
    }
}
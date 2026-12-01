import "std/wren/math/vec2" for Vec2

class Window {
    // setters
    foreign static size=(v)
    foreign static position=(v)
    foreign static universe_size=(v)
    foreign static fullscreen=(v)
    foreign static maximised=(v)
    foreign static resizable=(v)
    foreign static bordered=(v)
    foreign static force_universe_scale=(v)
    foreign static name=(v)
    foreign static version=(v)

    // update
    foreign static apply_config()

    // getters
    foreign static scale
    foreign static size
    foreign static position
    foreign static universe_size
    foreign static offset
    foreign static change
}
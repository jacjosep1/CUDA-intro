#pragma once
#include <SDL2/SDL.h>
#include <vector>
#include <cstdint>

#include "util.hpp"

class Renderer {
public:
    Renderer() = default;

    // Call from main
    int loop();

    static inline constexpr int WIDTH{ 1300 };
    static inline constexpr int HEIGHT{ 850 };

private:
    util::vec2<double> focus{0.0, 0.0};
    double zoom{0.003};

    bool dragging{false};
    int last_mouse_x{0};
    int last_mouse_y{0};
};
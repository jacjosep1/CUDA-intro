#pragma once

#include <vector>
#include <cstdint>

#include "util.hpp"
#include "renderer.h"

class Mandelbrot {
public:
    Mandelbrot();
    ~Mandelbrot();

    void draw(
        std::vector<uint32_t> &pixels,
        const util::vec2<double> &focus,
        const double zoom
    );

    static inline constexpr uint32_t MAX_ITER{ 1000 };
    static inline constexpr double ESCAPE_RADIUS{ 4.0 };

private:  
    static inline constexpr unsigned int BLOCK_SIZE{ 32U };

    uint32_t* device_pixels{nullptr};
    static inline constexpr size_t RENDER_BITS{ 
        Renderer::WIDTH * Renderer::HEIGHT * sizeof(uint32_t) 
    };
};
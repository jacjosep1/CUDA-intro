
#include <cuda_runtime.h>
#include <iostream>
#include <cstdint>

#include "renderer.h"
#include "util.hpp"

#include "mandelbrot.h"

Mandelbrot::Mandelbrot() {
    cudaMalloc(
        &device_pixels, 
        RENDER_BITS
    );
}

Mandelbrot::~Mandelbrot() {
    cudaFree(device_pixels);
}

__global__ void compute_pixels(
    uint32_t *pixels,
    const util::vec2<double> focus,
    const double zoom
) {
    const unsigned int pixel_x{ threadIdx.x + blockIdx.x * blockDim.x };
    const unsigned int pixel_y{ threadIdx.y + blockIdx.y * blockDim.y };
    if (pixel_x >= Renderer::WIDTH || pixel_y >= Renderer::HEIGHT) return;

    // Transform coordinates
    const double cx{ 
        (static_cast<double>(pixel_x) - Renderer::WIDTH / 2.0) * zoom - focus.x 
    };
    const double cy{ 
        (static_cast<double>(pixel_y) - Renderer::HEIGHT / 2.0) * zoom - focus.y 
    };

    uint32_t iteration{ 0 };
    double zx{ 0.0 };
    double zy{ 0.0 };

    while (
        zx*zx + zy*zy < Mandelbrot::ESCAPE_RADIUS &&
        iteration < Mandelbrot::MAX_ITER
    ) {
        const double tmp_zx{ zx*zx - zy*zy + cx };
        zy = 2*zx*zy + cy;
        zx = tmp_zx;
        ++iteration;
    }

    const unsigned int global_pixel{ pixel_y * Renderer::WIDTH + pixel_x };
    if (iteration >= Mandelbrot::MAX_ITER) {
        pixels[global_pixel] = 0xFF000000;
    } else {
        pixels[global_pixel] = 0xFF000000 | (
            0x00FFFFFF * iteration / Mandelbrot::MAX_ITER
        );
    }
}

void Mandelbrot::draw(
    std::vector<uint32_t> &pixels,
    const util::vec2<double> &focus,
    const double zoom
) {
    dim3 block(BLOCK_SIZE, BLOCK_SIZE);
    dim3 grid(
        util::ceil_div(Renderer::WIDTH, block.x),            
        util::ceil_div(Renderer::HEIGHT, block.y)              
    );
    compute_pixels<<<grid, block>>>(device_pixels, focus, zoom);

    cudaDeviceSynchronize();

    cudaMemcpy(
        pixels.data(),
        device_pixels,
        RENDER_BITS,
        cudaMemcpyDeviceToHost
    );
}
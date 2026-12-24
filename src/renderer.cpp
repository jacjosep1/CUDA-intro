#include <cmath>
#include <vector>

#include "mandelbrot.h"
#include "util.hpp"

#include "renderer.h"

int Renderer::loop() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        SDL_Log("SDL could not initialize! SDL_Error: %s", SDL_GetError());
        return 1;
    }

    SDL_Window* window{ SDL_CreateWindow(
        "Mandelbrot Viewer",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WIDTH, HEIGHT,
        SDL_WINDOW_SHOWN
    )};

    SDL_Renderer* renderer{ SDL_CreateRenderer(
        window, 
        -1, 
        SDL_RENDERER_ACCELERATED
    )};

    SDL_Texture* texture{ SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        WIDTH, HEIGHT
    )};

    std::vector<uint32_t> pixels(WIDTH * HEIGHT, 0xFF000000);

    bool running{ true };
    SDL_Event event;

    Mandelbrot mandelbrot;

    while (running) {
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    running = false;
                    break;

                // Mouse wheel zoom
                case SDL_MOUSEWHEEL: {
                    int mouse_x, mouse_y;
                    SDL_GetMouseState(&mouse_x, &mouse_y);

                    double before_x {
                        focus.x - (mouse_x - WIDTH / 2.0) * zoom
                    };
                    double before_y {
                        focus.y - (mouse_y - HEIGHT / 2.0) * zoom
                    };

                    zoom *= std::pow(0.9, event.wheel.y);

                    focus.x = before_x + (mouse_x - WIDTH / 2.0) * zoom;
                    focus.y = before_y + (mouse_y - HEIGHT / 2.0) * zoom;

                    break;
                }

                // Middle mouse button pan
                case SDL_MOUSEBUTTONDOWN:
                    if (event.button.button == SDL_BUTTON_MIDDLE) {
                        dragging = true;
                        last_mouse_x = event.button.x;
                        last_mouse_y = event.button.y;
                    }
                    break;

                case SDL_MOUSEBUTTONUP:
                    if (event.button.button == SDL_BUTTON_MIDDLE) {
                        dragging = false;
                    }
                    break;

                // Mouse drag for pan
                case SDL_MOUSEMOTION:
                    if (dragging) {
                        focus.x += (event.motion.x - last_mouse_x) * zoom;
                        focus.y += (event.motion.y - last_mouse_y) * zoom;

                        last_mouse_x = event.motion.x;
                        last_mouse_y = event.motion.y;
                    }
                    break;
            }
        }

        mandelbrot.draw(
            pixels,
            focus,
            zoom
        );

        SDL_UpdateTexture(texture, nullptr, pixels.data(), WIDTH * sizeof(uint32_t));
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, texture, nullptr, nullptr);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
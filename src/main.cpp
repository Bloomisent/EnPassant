#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>
#include <iostream>

#include "include/handler.hpp"

const Vector2 window_size = {
    1000.0f,
    800.0f
};

int main() {
    HandlerTupleOne* init = Init_Prog("Space Simulator 2", window_size);
    SDL_Window* window = init->win;
    SDL_Renderer* renderer = init->rend;

    bool running = true;
    SDL_Event event;

    // Main loop
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        // Clear screen with dark blue
        SDL_SetRenderDrawColor(renderer, 25, 40, 65, 255);
        SDL_RenderClear(renderer);

        // Present the rendered frame
        SDL_RenderPresent(renderer);
    }

    // Clean up
    HandlerTupleOne_Destroy(init);
    Exit_Prog();
    return 0;
}

#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>

#include "include/handler.hpp"

const Vector2 window_size = {
    1000.0f,
    800.0f
};

int main() {
    HandlerTupleOne* init = Init_Prog("Space Simulator 2", window_size);
    SDL_Window* window = init->win;
    SDL_Renderer* renderer = init->rend;
    bool *running = &(init->running);

    // Main loop
    while (*running) {
        Receive_Events(init);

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

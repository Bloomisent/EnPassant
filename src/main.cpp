#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>

#include <glad/glad.h>

#include "include/handler.hpp"

const Vector2 window_size = {
    1000.0f,
    800.0f
};

int main() {
    HandlerTupleOne* init = Init_Prog("Quist", window_size);
    SDL_Window* window = init->win;
    SDL_GLContext context = init->gl;
    bool *running = &(init->running);

    // Main loop
    while (*running) {
        Receive_Events(init);

        glClearColor(25/255.f, 40/255.f, 65/255.f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        SDL_GL_SwapWindow(window);
    }

    // Clean up
    HandlerTupleOne_Destroy(init);
    Exit_Prog();
    return 0;
}

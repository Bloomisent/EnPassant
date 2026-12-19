#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>

#include <glad/glad.h>

#include <iostream>
#include <cstdlib>

#include "../include/handler.hpp"

HandlerTupleOne* HandlerTupleOne_Create(SDL_Window* win, SDL_GLContext gl, SDL_Event event) {
    HandlerTupleOne* t = new HandlerTupleOne{win, gl, event, true};
    return t;
}

void HandlerTupleOne_Destroy(HandlerTupleOne *t) {
    SDL_Window* window=t->win;
    if (t->gl)  SDL_GL_DeleteContext(t->gl);
    if (t->win) SDL_DestroyWindow(t->win);
    return (void)0;
}

HandlerTupleOne* Init_Prog(const char* title, Vector2 size){
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << '\n';
        exit(1);
    }
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);          // depth buffer for 3D
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    SDL_Window* window = SDL_CreateWindow(
        title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        (int)size.x, (int)size.y,
        SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!window) { std::cerr << "Window error: " << SDL_GetError() << '\n'; exit(1); }

    SDL_GLContext gl = SDL_GL_CreateContext(window);
    if (!gl) { std::cerr << "GL context error: " << SDL_GetError() << '\n'; exit(1); }

    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
        std::cerr << "Failed to load OpenGL functions\n"; exit(1);
    }

    SDL_GL_SetSwapInterval(1);                // vsync
    glEnable(GL_DEPTH_TEST);                  // the key 3D switch
    glViewport(0, 0, (int)size.x, (int)size.y);

    SDL_Event event;

    std::cout << "GL " << glGetString(GL_VERSION) << '\n';
    return HandlerTupleOne_Create(window, gl, event);
}

void Exit_Prog(void){
    SDL_Quit();
    return (void)0;
}


void Receive_Events(HandlerTupleOne* t){
    while (SDL_PollEvent(&t->event)) {
        if (t->event.type == SDL_QUIT) t->running = false;
        if (t->event.type == SDL_WINDOWEVENT && t->event.window.event == SDL_WINDOWEVENT_RESIZED) {
            glViewport(0, 0, t->event.window.data1, t->event.window.data2);
        }
    }
    return (void)0;
}

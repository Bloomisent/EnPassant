#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>

#include <glad/glad.h>

#include "../include/types.hpp"

struct HandlerTupleOne {
    SDL_Window* win;
    SDL_GLContext gl;
    SDL_Event event;
    bool running;
};

HandlerTupleOne* HandlerTupleOne_Create(SDL_Window* win, SDL_GLContext gl, SDL_Event event);
void HandlerTupleOne_Destroy(HandlerTupleOne* t);

HandlerTupleOne* Init_Prog(const char* title, Vector2 size);
void Exit_Prog(void);

void Receive_Events(HandlerTupleOne* t);

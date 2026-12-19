#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>

#include "../include/types.hpp"

struct HandlerTupleOne {
    SDL_Window* win;
    SDL_Renderer* rend;
};

void HandlerTupleOne_Destroy(HandlerTupleOne* t);
HandlerTupleOne* HandlerTupleOne_Create(void);

HandlerTupleOne* Init_Prog(const char* title, Vector2 size);
void Exit_Prog(void);

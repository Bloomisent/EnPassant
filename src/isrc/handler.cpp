#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_render.h>

#include <iostream>
#include <cstdlib>

#include "../include/handler.hpp"

HandlerTupleOne* HandlerTupleOne_Create(SDL_Window* win, SDL_Renderer* rend, SDL_Event event) {
    HandlerTupleOne* t = new HandlerTupleOne{win, rend, event, true};
    return t;
}

void HandlerTupleOne_Destroy(HandlerTupleOne *t) {
    SDL_Renderer* renderer=t->rend;
    SDL_Window* window=t->win;
    if (renderer != nullptr) SDL_DestroyRenderer(renderer);
    if (window != nullptr) SDL_DestroyWindow(window);
    delete t;
    return (void)0;
}

HandlerTupleOne* Init_Prog(const char* title, Vector2 size){
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << '\n';
        exit(1);
    }

    SDL_Window* window = SDL_CreateWindow(
        title,
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        (int)size.x, (int)size.y,
        SDL_WINDOW_SHOWN
    );

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );

    SDL_Event event;

    return HandlerTupleOne_Create(window, renderer, event);
}

void Exit_Prog(void){
    SDL_Quit();
    return (void)0;
}


void Receive_Events(HandlerTupleOne* t){
    SDL_Event event = t->event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            t->running = false;
            std::cout << "quitting.\n";
        }
    }
    return (void)0;
}

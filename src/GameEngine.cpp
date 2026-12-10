#include "GameEngine.h"
#include <cstdio>
#include "Constants.h"
#include <iostream>
#include <cstddef>

//När SDL registrerar högerpil anropa Player::onKeyRight()
//När SDL registrerar vänsterpil anropa Player::onKeyLeft()

GameEngine::GameEngine(){
     if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
    }
    window = SDL_CreateWindow("GUIExempel", constants::gScreenWidth, constants::gScreenHeight,0);
    if (!window){
        std::cerr << "Error 0: " << SDL_GetError() << std::endl;
        std::exit(EXIT_FAILURE);
    }
    renderer = SDL_CreateRenderer(window, NULL);
    if (!renderer){
        SDL_DestroyWindow(window);
        std::cerr << "Error 1: " << SDL_GetError() << std::endl;
        std::exit(EXIT_FAILURE);
    }
}

GameEngine::~GameEngine(){
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void GameEngine::run(){
    running = true;
        while (running){
            SDL_Event event;
            while (SDL_PollEvent(&event)){
                switch (event.type){
                    case SDL_EVENT_QUIT:
                        running = false; 
                        break;
                } // switch
            } // while event
        } // while running
}

GameEngine engine;
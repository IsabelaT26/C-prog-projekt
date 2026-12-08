#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>


class GameEngine{
public:
    GameEngine();
    ~GameEngine();
    void run();
protected:
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    bool running;

};

extern GameEngine engine;
#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <string>

class GameEngine{
public:
    GameEngine();
    ~GameEngine();
    void run();
    bool setBackgroundImage(const std::string& imagePath);
protected:
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* background = nullptr;
    bool running;
    void processEvents();
    void render();

};

extern GameEngine engine;
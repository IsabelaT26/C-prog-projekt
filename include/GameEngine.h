#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <string>

class GameEngine{
public:
    GameEngine(int width, int height);
    ~GameEngine();
    void run();
    bool setBackgroundImage(const std::string& imagePath);
    void stop();
    int getWidth() const;
    int getHeight() const;
protected:
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* background = nullptr;
    int width;
    int height;
    bool running;
    void processEvents();
    void render();

};

extern GameEngine engine;
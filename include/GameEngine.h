#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <string>
#include "Sprite.h"
#include <memory>
#include <vector>


typedef std::unique_ptr<Sprite> spritePointer;
class GameEngine{
public:
    GameEngine(int width, int height);
    ~GameEngine();
    void run();
    bool setBackgroundImage(const std::string& imagePath);
    void stop();
    int getWidth() const;
    int getHeight() const;
    void addSprite(spritePointer sprite);
    void removeSprite(Sprite& sprite);
    void applySpriteChanges();
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* background = nullptr;
    int width;
    int height;
    std::vector<spritePointer> pendingAdditions;
    std::vector<spritePointer> sprites;
    std::vector<Sprite*> pendingRemovals;
    bool running;
    void processEvents();
    void render();
};

extern GameEngine engine;
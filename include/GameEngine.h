#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <string>
#include "Sprite.h"
#include <memory>
#include <vector>
#include <unordered_map>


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
    const std::vector<std::unique_ptr<Sprite>>& getSprites() const; //att bara läsa Sprites bra idee eller ej??

    
    SDL_Texture* loadTexture(const std::string& imagePath);
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* background = nullptr;
    int width;
    int height;
    std::vector<spritePointer> pendingAdditions;
    std::vector<spritePointer> sprites;
    std::vector<Sprite*> pendingRemovals;
    std::unordered_map<std::string, SDL_Texture*> textures;
    bool running;
    void processEvents();
    void render();
    void applySpriteChanges();
};

extern GameEngine engine;
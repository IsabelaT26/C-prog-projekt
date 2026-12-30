#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>
#include "Sprite.h"
#include <memory>
#include <vector>
#include <unordered_map>
#include "Updatable.h"
#include <functional>

// Spelmotor (API)
// Hanterar spelloopen, händelser, rendering, uppdatering av objekt,
// resurser och kollisionsdetektering.

typedef std::unique_ptr<Sprite> spritePointer;
typedef std::unique_ptr<Updatable> updatablePtr;
class GameEngine{
public:
    GameEngine(int width, int height);
    ~GameEngine();
    void run(int maxFrames = 0);
    bool setBackgroundImage(const std::string& imagePath);
    bool setFont(const std::string& fontPath, float fontSize);
    void stop();
    void pause();
    void resume();
    int getWidth() const;
    int getHeight() const;

    void addSprite(spritePointer sprite);
    void removeSprite(Sprite& sprite);
    void addUpdatable(updatablePtr item);
    void updateSprites();

    void setCollisionHandler(std::function<void(Sprite&, Sprite&)> handler);
    void setOverlayRenderer(std::function<void(GameEngine&)> newOverlayRenderer);
    void drawText(const std::string& text, float x, float y);

    SDL_Texture* loadTexture(const std::string& imagePath);
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* background = nullptr;
    TTF_Font* font = nullptr;
    int width;
    int height;
    std::vector<spritePointer> pendingAdditions;
    std::vector<spritePointer> sprites;
    std::vector<Sprite*> pendingRemovals;
    std::vector<updatablePtr> updatables;
    std::unordered_map<std::string, SDL_Texture*> textures;
    std::function<void(Sprite&, Sprite&)> collisionHandler;
    std::function<void(GameEngine&)> overlayRenderer;
    bool running;
    bool paused = false;
    void processEvents();
    void render();
    void applySpriteChanges();
    void updateUpdatables();
    void checkCollisions();
    bool isPendingRemoval(Sprite* spritePtr) const;
};

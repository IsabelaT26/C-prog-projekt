#pragma once

#include <SDL3/SDL.h>
#include "Updatable.h"

// Spelmotor (API)
// Gemensam basklass för spelets visuella objekt.
// Hanterar position, storlek, rendering och kollisionskontroll.

class GameEngine;

class Sprite: public Updatable{
    friend class GameEngine;
    private:
    float x;
    float y;
    float width;
    float height;
    SDL_Texture* image;
    void draw(SDL_Renderer* renderer);

    protected:
    void setX(float x);
    void setY(float y);


    public:
    Sprite(float corX, float corY, float wid, float heig,SDL_Texture* imagePath);
    virtual void onKeyDown(SDL_Keycode key, GameEngine& engine);
    virtual ~Sprite() = default;
    virtual void onKeyUp(SDL_Keycode key, GameEngine& engine);
    virtual void onMouseDown(Uint8 button, float x, float y, GameEngine& engine);
    virtual void onMouseUp(Uint8 button, float x, float y, GameEngine& engine);
    float getX() const;
    float getY() const;
    float getWidth() const;
    float getHeight() const;
    bool overlaps(const Sprite& other)const;
    Sprite(const Sprite& other) = delete;
    Sprite& operator=(const Sprite& other) = delete;
    
    
};
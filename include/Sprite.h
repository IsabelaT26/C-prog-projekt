#pragma once

#include <SDL3/SDL.h>

class Sprite{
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
    virtual void update() = 0;
    float getX() const;
    float getY() const;
    float getWidth() const;
    float getHeight() const;
    bool overlaps(const Sprite& other)const;
    
    
};
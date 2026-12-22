#pragma once

#include "Sprite.h"

class GameEngine;

class Player : public Sprite{
    private:
    float speed = 4.0f;
    bool movingLeft();
    bool movingRight();
    

    public:
    Player(float x, float y, float width, float height, SDL_Texture* image);
    void onKeyLeft();
    void onKeyRight();
    void shoot(GameEngine& engine);
    void onKeyDown(SDL_Keycode key, GameEngine& engine) override;
    void update(GameEngine& engine) override;

};
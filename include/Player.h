#pragma once

#include "Sprite.h"

class GameEngine;

class Player : public Sprite{
    private:
    float speed = 4.0f;
    bool movingLeft();
    bool movingRight();
    

    public:
    Player(float x, float y);
    void onKeyLeft();
    void onKeyRight();
    void shoot(GameEngine& engine);

};
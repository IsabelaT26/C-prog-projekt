#pragma once

#include "Sprite.h"

// Spelklass
// Representerar spelarens rymdskepp och hanterar
// spelarens rörelser och avfyrning av laserskott.

class GameEngine;

class Player : public Sprite{
    private:
    float speed = 4.0f;
    bool movingLeft = false;
    bool movingRight = false;
    

    public:
    Player(float x, float y, float width, float height, SDL_Texture* image);
    
    void shoot(GameEngine& engine);
    void onKeyDown(SDL_Keycode key, GameEngine& engine) override;
    void onKeyUp(SDL_Keycode key, GameEngine& engine) override;
    void update(GameEngine& engine) override;

};
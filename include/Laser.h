#pragma once
#include "Sprite.h"
#include "Player.h"

// Spelklass
// Representerar ett laserskott och hanterar dess rörelse
// samt borttagning när det lämnar spelplanen.

class Laser: public Sprite{
    private:
    float speed = 4.0f;

    public:
    Laser(const Player& player, SDL_Texture* image);
    void update(GameEngine& engine) override;


};


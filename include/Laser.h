#pragma once
#include "Sprite.h"
#include "Player.h"
class Laser: public Sprite{
    private:
    float speed = 4.0f;

    public:
    Laser(const Player& player, SDL_Texture* image);
    void update(GameEngine& engine) override;


};


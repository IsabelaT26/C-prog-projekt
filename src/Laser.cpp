#include "Laser.h"
#include "Player.h" 
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "GameEngine.h"

//koordinater och wid och heig ska komma från Player
Laser::Laser(const Player& player, SDL_Texture* image)
    : Sprite(
          player.getX() + player.getWidth() / 2.0f - 5.0f,
          player.getY() - 22.0f,
          10.0f,
          22.0f,
          image)
{}

void Laser::update(GameEngine& engine){
    setY(getY() - speed);

    if(getY() + getHeight() <= 0){
        engine.removeSprite(*this);
    }
}
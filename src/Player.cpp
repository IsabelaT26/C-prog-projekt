#include "Player.h"
#include "GameEngine.h"
#include "Laser.h"
#include "Constants.h"
#include <memory>

Player::Player(float x, float y, float width, float height, SDL_Texture* image)
    : Sprite(x, y, width, height, image)
{}


void Player::shoot(GameEngine& engine) {
    if (SDL_Texture* image = engine.loadTexture("resources/images/laserr.jpeg")) {
        engine.addSprite(std::make_unique<Laser>(*this, image));
    }
}

void Player::update(GameEngine& engine){
    if (movingLeft){
        setX(getX() - speed);
    }
    if (movingRight){
        setX(getX() + speed);
    }
    if(getX() < 0){
        setX(0);
    }
    if (getX() + getWidth() > engine.getWidth()){
        setX(engine.getWidth() - getWidth());
    }

}
void Player::onKeyDown(SDL_Keycode key, GameEngine& engine){
                    if (key == SDLK_LEFT){
                        movingLeft = true;
                    } 
                    if (key == SDLK_RIGHT){
                        movingRight = true;
                    } 
                    if (key == SDLK_SPACE){
                        shoot(engine);
                    }
                    


}

void Player::onKeyUp(SDL_Keycode key, GameEngine& engine){
    if (key == SDLK_LEFT){
        movingLeft = false;
    }
    if (key == SDLK_RIGHT){
        movingRight = false;
    }


}
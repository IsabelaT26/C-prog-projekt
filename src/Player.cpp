#include "Player.h"
#include "GameEngine.h"
#include "Laser.h"
#include "Constants.h"

Player::Player(float x, float y, float width, float height, SDL_Texture* image)
    : Sprite(x, y, width, height, image)
{}
void Player::onKeyLeft(){
    setX(getX() - speed);
}
void Player::onKeyRight(){
    setX(getX() + speed);
}


void Player::shoot(GameEngine& engine) {
    if (SDL_Texture* image = engine.loadTexture(constants::laser_img_str)) {
        engine.addSprite(std::make_unique<Laser>(*this, image));
    }
}

void Player::update(GameEngine& engine){

}
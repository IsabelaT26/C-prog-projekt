#include "Player.h"
#include "GameEngine.h"
#include "Laser.h"

Player::Player(float corX, float corY){
    setX(corX);
    setY(corY);
}
void Player::onKeyLeft(){
    setX(getX() - speed);
}
void Player::onKeyRight(){
    setX(getX() + speed);
}
void Player::shoot(GameEngine& engine){
    
    engine.addSprite(std::make_unique<Laser>(*this));

}
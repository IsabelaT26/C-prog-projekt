#include "Player.h"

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
void Player::shoot(){
    Laser laser();

}
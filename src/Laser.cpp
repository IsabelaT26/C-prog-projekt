#include "Laser.h"
#include "Player.h" // kanske bara class Player; ??

//koordinater och wid och heig ska komma från Player
Laser::Laser(const Player& player)
: Sprite(player.getX() + (player.getWidth() / 2.0) - (10 / 2), player.getY() - 22, 10, 22, IMG_LoadTexture("resources/images/laser.png")){
    
}
void Laser::update(){
    setY(getY() - speed);
}
#include "Laser.h"
#include "Player.h"

//koordinater och wid och heig ska komma från Player
Laser::Laser(const Player& player){
    setX(player.getX() + (player.getWidth() / 2.0) - (getWidth() / 2));
    setY(player.getY() - getHeight());
   

}
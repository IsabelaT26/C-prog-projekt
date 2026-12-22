#include "Alien.h"


Alien::Alien(float corX, float corY, float wid, float heig,SDL_Texture* imagePath)
: Sprite(corX, corY, wid, heig, imagePath){}

void Alien::update(GameEngine& engine){
    // tom eftersom tänker att AlienController ska sköta alla Aliens rörelse
    
}
void Alien::move(float corX, float corY){
    setX(getX() + corX);
    setY(getY() + corY);

}
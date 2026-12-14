#include "Alien.h"


Alien::Alien(float corX, float corY, float wid, float heig,SDL_Texture* imagePath)
: Sprite(corX, corY, wid, heig, imagePath){}

void Alien::update(){
    //ska man ha någon klass som hanterar alla Aliens och man kollar om någon av Aliens nuddar kanterna och då får de byta riktning?
}
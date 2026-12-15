#pragma once

#include "Sprite.h"
class Alien: public Sprite{
    private:

    public:
    Alien(float corX, float corY, float wid, float heig,SDL_Texture* imagePath);
    void update();
    void move(float corX, float corY);




};

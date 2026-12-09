#include "Sprite.h"
    
    Sprite::Sprite(float corX, float corY, float wid, float heig,SDL_Texture* imagePath )
    : x{corX},
    y{corY},
    width{wid},
    height{heig},
    image{imagePath}
    {}

    float Sprite::getX(){
        return x;
    }
    float Sprite::getY(){
        return y;
    }
    float Sprite::getWidth(){
        return width;
    }
    float Sprite::getHeight(){
        return height;
    }
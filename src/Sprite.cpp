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
    bool Sprite::overlaps(const Sprite& other)const{
        if ((x < (other.x + other.width) && ((x + width) > other.x))&&((y < (other.y + other.height)) && ((y + height) > other.y))) {
            return true;
        }
        return false;
        
    }
    void Sprite::setX(float newX){
        x = newX;
    }
    void Sprite::setY(float newY){
        y = newY;
    }
    
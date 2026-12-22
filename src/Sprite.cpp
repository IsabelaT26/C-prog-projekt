#include "Sprite.h"
    
    Sprite::Sprite(float corX, float corY, float wid, float heig,SDL_Texture* imagePath )
    : x{corX},
    y{corY},
    width{wid},
    height{heig},
    image{imagePath}
    {}

    float Sprite::getX() const{
        return x;
    }
    float Sprite::getY() const{
        return y;
    }
    float Sprite::getWidth() const{
        return width;
    }
    float Sprite::getHeight() const{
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

    void Sprite::draw(SDL_Renderer* renderer){

        SDL_FRect rectangel={
            x, y, width, height


        };
        SDL_RenderTexture(renderer, image, nullptr, &rectangel );
        
    }

    void Sprite::onKeyDown(SDL_Keycode key, GameEngine& engine){}

    void Sprite::onKeyUp(SDL_Keycode key, GameEngine& engine){}

    void Sprite::onMouseDown(Uint8 button, float x, float y, GameEngine& engine){}

    void Sprite::onMouseUp(Uint8 button, float x, float y, GameEngine& engine){}
    
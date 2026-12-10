#include <SDL3/SDL.h>

class Sprite{
    private:
    float x;
    float y;
    float width;
    float height;
    SDL_Texture* image;


    public:
    Sprite(float corX, float corY, float wid, float heig,SDL_Texture* imagePath);
    virtual ~Sprite() = default;
    virtual void update() = 0;
    float getX();
    float getY();
    float getWidth();
    float getHeight();
    void setX(float newX);
    void setY(float newY);
    bool overlaps(const Sprite& other)const;
    
    
};
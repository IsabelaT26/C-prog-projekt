#include "Sprite.h"
class Sprite{
    private:
    float x;
    float y;
    float width;
    float height;
    SDL_Texture* image;

    public:
    Sprite::Sprite(float corX, float corY, float wid, float heig,SDL_Texture* imagePath )
    : x{corX},
    y{corY},
    width{wid},
    height{heig},
    image{imagePath}
    {}

    virtual ~Sprite() = default;
    virtual void update() = 0;



};
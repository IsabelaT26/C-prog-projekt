#include "Sprite.h"
class Alien: public Sprite{
    private:
    float speed = 4.0f;
    int direction;

    public:
    Alien(float corX, float corY, float wid, float heig,SDL_Texture* imagePath);
    void update();




};
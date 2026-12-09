#include "Sprite.h"

class Player : public Sprite{

    public:
    void onKeyLeft(key, GameEngine& engine);
    void onKeyRight(key, GameEngine& engine);

};
#pragma once

#include "Alien.h"
#include <vector>
class GameEngine;

class AlienController{
    private:
    std::vector<Alien*> aliens;
    int direction = 1;
    float speed = 4.0f;

    public:
    void update(GameEngine& engine);
    void createAliens(GameEngine& engine); 
    void removeAlien(Alien* alien);


};
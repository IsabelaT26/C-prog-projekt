#pragma once

#include "Alien.h"
#include <vector>

class AlienController{
    private:
    std::vector<Alien> aliens;
    int direction = 1;
    float speed = 4.0f;

    public:
    void update();


};
#pragma once
#include "GameEngine.h"


//A general interface for objects that 
//need to be updated during the game loop, 
//regardless of whether they have a visual representation.
//This class is part of the API

class Updatable {
public:
    virtual void update(GameEngine& engine) = 0;
    virtual ~Updatable() = default;
};
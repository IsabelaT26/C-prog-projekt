#pragma once

#include "Alien.h"
#include <vector>

#pragma once

#include <vector>
#include "Updatable.h"

class Alien;
class GameEngine;

class AlienController : public Updatable {
public:
    AlienController(float speed, float dropDistance);

    void addAlien(Alien& alien);
    void removeAlien(Alien& alien);

    void update(GameEngine& engine) override;

private:
    std::vector<Alien*> aliens;

    float speed;
    int direction = 1; 
    float dropDistance;//determines how far the aliens descends when reaching a boundary.

    bool wouldHitEdge(float dx, GameEngine& engine) const;
    void moveAll(float dx, float dy);
};
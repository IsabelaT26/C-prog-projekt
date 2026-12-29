#pragma once

#include <vector>
#include "Updatable.h"
#include <functional>
class Alien;
class GameEngine;


class AlienController : public Updatable {
public:
    AlienController(float speed, float dropDistance);
    void addAlien(Alien& alien);
    void removeAlien(Alien& alien);
    void update(GameEngine& engine) override;
    void createAliens(GameEngine& engine);
    int getAlienCount() const;
    void setBottomReachedHandler(std::function<void()> handler);

private:
    std::vector<Alien*> aliens;
    float speed;
    int direction = 1; 
    float dropDistance;//determines how far the aliens descends when reaching a boundary.
    int countingAliens;

    bool wouldHitEdge(float dx, GameEngine& engine) const;
    void moveAll(float dx, float dy);
    bool hasReachedBottom(const GameEngine& engine) const;
    std::function<void()> bottomReachedHandler;
};
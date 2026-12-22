#pragma once
#include "GameEngine.h"
#include "AlienController.h"
<<<<<<< HEAD
=======


>>>>>>> main
class Game{
    private:
    GameEngine engine;
    AlienController alienController;
    int score;
    int remainingAliens;

    public:
    Game();
    void run();
    void createSprites();
    void handleCollision(Sprite& first, Sprite& second);
    void drawOverlay();
    int getScore() const;
    void increaseScore();


};
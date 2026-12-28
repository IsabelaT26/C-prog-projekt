#pragma once
#include "GameEngine.h"
#include "AlienController.h"
#include <memory>

enum class GameState{
    Running,
    Won,
    Lost
};


class Game{
    private:
    GameEngine engine;
    int score;
    int remainingAliens;
    AlienController* alienControllerPtr = nullptr;
    GameState state = GameState::Running;
    void setState(GameState newState);

    public:
    Game();
    void run();
    void createSprites();
    void handleCollision(Sprite& first, Sprite& second);
    void drawOverlay();
    int getScore() const;
    void increaseScore();


};
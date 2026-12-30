#pragma once
#include "GameEngine.h"
#include "AlienController.h"
#include <memory>

enum class GameState{
    Running,
    Won,
    Lost
};

// Spelklass
// Hanterar spelets regler, skapande av spelobjekt,
// kollisionsreaktioner, poäng och speltillstånd.


class Game{
    private:
    GameEngine engine;
    int score;
    AlienController* alienControllerPtr = nullptr;
    GameState state = GameState::Running;
    void setState(GameState newState);

    public:
    Game();
    void run(int maxFrames = 0);
    void createSprites();
    void handleCollision(Sprite& first, Sprite& second);
    int getScore() const;
    void increaseScore();


};
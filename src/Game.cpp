#include "Game.h"
#include <memory>
#include <utility>
#include "Player.h" //eftersom vi skapar objekt
#include "Laser.h"


Game::Game()
    : engine(900, 900), alienController(std::make_unique <AlienController>(4.0f, 2.0f)){
        alienController->createAliens(engine);
        remainingAliens = alienController->getAlienCount();
        engine.addUpdatable(std::move(alienController));
        score = 0;
        
        
    }
/*
void Game::createSprites(){
auto p1 = std::make_unique<Player>(5, 10, 15, 15, "player.jpg"); // hitta någon bild på Player och lägg i constans
engine.addSprite(std::move(p1));
alienController.createAliens(engine);


}

void Game::handleCollision(Sprite& first, Sprite& second){
    
        auto first_Sprite = dynamic_cast<Laser*>(&first);
        auto second_Sprite = dynamic_cast<Alien*>(&second);

        if (first_Sprite != nullptr && second_Sprite != nullptr){
            alienController.removeAlien(*second_Sprite);
            engine.removeSprite(*first_Sprite);
            engine.removeSprite(*second_Sprite);
            increaseScore();

            return;
        }
        auto first_Sprite_alt = dynamic_cast<Alien*>(&first);
        auto second_Sprite_alt = dynamic_cast<Laser*>(&second);

        if(first_Sprite_alt != nullptr && second_Sprite_alt != nullptr){
            alienController.removeAlien(*first_Sprite_alt);
            engine.removeSprite(*first_Sprite_alt);
            engine.removeSprite(*second_Sprite_alt);
            increaseScore();
            return;
            
        }
        

    }

    


}
int Game::getScore() const{
        return score;

    }
void Game::increaseScore(){
    score++;
    }
*/
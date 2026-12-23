#include "Game.h"
#include <memory>
#include <utility>
#include "Player.h" //eftersom vi skapar objekt
#include "Laser.h"
#include "Alien.h" //la till det
#include "AlienController.h" //la ill 
#include <iostream>
#include "Constants.h"


Game::Game()
    : engine(900, 800), alienController(std::make_unique <AlienController>(1.0f, 4.0f)){
        alienControllerPtr = alienController.get();

        createSprites();
        remainingAliens = alienController->getAlienCount();
        engine.addUpdatable(std::move(alienController));
        score = 0;
        engine.setCollisionHandler([this](Sprite& first, Sprite& second){
            handleCollision(first, second);
        });
        if(!engine.setFont("resources/font/Geneva.ttf", 30)){
            std::cout << "Kunde inte ladda font";
        }else{
            std::cout << "Kunde ladda font";
        }

        engine.setOverlayRenderer([this](GameEngine& engine){
            if (gameWon){
                engine.drawText("You have won!", 350, 350);
            }
        });
    }

void Game::createSprites(){
SDL_Texture* playerPicture = engine.loadTexture(constants::player_str);    
auto p1 = std::make_unique<Player>(450, 730, 65, 65, playerPicture);
engine.addSprite(std::move(p1));
alienController->createAliens(engine);


}

void Game::run(){
    engine.run();

}

void Game::handleCollision(Sprite& first, Sprite& second){
    
        auto first_Sprite = dynamic_cast<Laser*>(&first);
        auto second_Sprite = dynamic_cast<Alien*>(&second);

        if (first_Sprite != nullptr && second_Sprite != nullptr){
            alienControllerPtr->removeAlien(*second_Sprite);
            engine.removeSprite(*first_Sprite);
            engine.removeSprite(*second_Sprite);
            increaseScore();
            remainingAliens = alienControllerPtr->getAlienCount();
            if(remainingAliens == 0){
                gameWon = true;
            }

            return;
        }
        auto first_Sprite_alt = dynamic_cast<Alien*>(&first);
        auto second_Sprite_alt = dynamic_cast<Laser*>(&second);

        if(first_Sprite_alt != nullptr && second_Sprite_alt != nullptr){
            alienControllerPtr->removeAlien(*first_Sprite_alt);
            engine.removeSprite(*first_Sprite_alt);
            engine.removeSprite(*second_Sprite_alt);
            increaseScore();
            remainingAliens = alienControllerPtr->getAlienCount();
            if(remainingAliens == 0){
                gameWon = true;
            }
            return;
            
        }
        

    }

    




int Game::getScore() const{
        return score;

    }
void Game::increaseScore(){
    score++;
    }

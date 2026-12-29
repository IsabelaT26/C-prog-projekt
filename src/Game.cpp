#include "Game.h"
#include <memory>
#include <utility>
#include "Player.h" //eftersom vi skapar objekt
#include "Laser.h"
#include "Alien.h" //la till det
#include "AlienController.h" //la ill 
#include <iostream>
#include "Constants.h"
#include <stdexcept>


Game::Game() : engine(900, 800){
    auto alienController = std::make_unique<AlienController>(2.0f, 6.0f);

    alienControllerPtr = alienController.get();
    
    createSprites();
    remainingAliens = alienController->getAlienCount();

    alienController->setBottomReachedHandler([this](){ setState(GameState::Lost);});
    
    engine.addUpdatable(std::move(alienController));
    score = 0;
    engine.setCollisionHandler([this](Sprite& first, Sprite& second){
        handleCollision(first, second);
    });
    if(!engine.setFont(constants::font_path, 30)){
        std::cout << "Could not load font!";
    }else{
        std::cout << "Font loaded";
    }

    engine.setOverlayRenderer([this](GameEngine& engine){
        if (state == GameState::Won){
            engine.drawText("You won!", 350, 350);
        }
        if (state == GameState::Lost){
            engine.drawText("You lost", 350, 350);
        }
    });
}

void Game::createSprites(){
    SDL_Texture* playerPicture = engine.loadTexture(constants::player_str);

    if(playerPicture == nullptr){
        throw std::runtime_error("Could not load player texture");
    }

    auto p1 = std::make_unique<Player>(450, 730, 65, 65, playerPicture);

    engine.addSprite(std::move(p1));

    alienControllerPtr->createAliens(engine);
}

void Game::run(){
    engine.run();

}

void Game::handleCollision(Sprite& first, Sprite& second){

    if (state != GameState::Running) {
        return;
    }
    
    auto first_Sprite = dynamic_cast<Laser*>(&first);
    auto second_Sprite = dynamic_cast<Alien*>(&second);

    if (first_Sprite != nullptr && second_Sprite != nullptr){
        alienControllerPtr->removeAlien(*second_Sprite);
        engine.removeSprite(*first_Sprite);
        engine.removeSprite(*second_Sprite);
        increaseScore();
        remainingAliens = alienControllerPtr->getAlienCount();
        if(remainingAliens == 0){
            state = GameState::Won;
            engine.pause();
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
            state =GameState::Won;
            engine.pause();
        }
        return;
        
    }
    auto alien_colision = dynamic_cast<Alien*>(&first);
    auto player_colision = dynamic_cast<Player*>(&second);

    if (alien_colision != nullptr && player_colision != nullptr){
        state = GameState::Lost;
        engine.pause();
        engine.removeSprite(*player_colision);

    }

    auto player_colision_alt = dynamic_cast<Player*>(&first);
    auto alien_colision_alt = dynamic_cast<Alien*>(&second);

    if (alien_colision_alt != nullptr && player_colision_alt != nullptr){
        state = GameState::Lost;
        engine.pause();
        engine.removeSprite(*player_colision_alt);

    }
    

}

void Game::setState(GameState newState){
    state = newState;

    if(state == GameState::Running){
        engine.resume();
    }else{
        engine.pause();
    }
}

int Game::getScore() const{
        return score;

    }
void Game::increaseScore(){
    score++;
    }

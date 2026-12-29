#include "AlienController.h"
#include "Alien.h"
#include <memory>
#include "GameEngine.h" 
#include <algorithm>
#include "Constants.h"
#include <stdexcept>

AlienController::AlienController(float speed, float dropDistance)
    :speed(speed), dropDistance(dropDistance){}

void AlienController::update(GameEngine& engine){
    if (!aliens.empty()){
    float move = speed * direction;
    if (wouldHitEdge(move, engine)){
        direction *= - 1.0;
        moveAll(0, dropDistance);
    }else{
        moveAll(move, 0);
    }
    if(hasReachedBottom(engine) && bottomReachedHandler){
        bottomReachedHandler();
    }
}}


void AlienController::createAliens(GameEngine& engine){
    SDL_Texture* alienPicture = engine.loadTexture(constants::alien_str); 

    if(alienPicture == nullptr){
        throw std::runtime_error("Could not load player texture");
    }

    for (int i = 0; i < 4; i++){
        for (int j = 0; j < 8; j++){
            int xPos = 0 + j * 105; //startX + j x * avstånd
            int yPos = 0 + i * 85;
            std::unique_ptr<Alien> a1 = std::make_unique<Alien>(xPos, yPos, 80, 70, alienPicture); 
            addAlien(*a1);
            engine.addSprite(std::move(a1));
        }
}}

void AlienController::removeAlien(Alien& alien){
    aliens.erase(
        std::remove(aliens.begin(), aliens.end(), &alien),
        aliens.end()
    );
}

void AlienController::addAlien(Alien& alien){
    aliens.push_back(&alien);
    countingAliens++;
}

bool AlienController::wouldHitEdge(float dx, GameEngine& engine) const{
    for (Alien* alien: aliens){
        if ((alien->getX() + alien->getWidth() + dx) > engine.getWidth()){
            return true;
        }
        if ((alien->getX() + dx ) < 0){
            return true;
        }
    }
    return false;
}

void AlienController::moveAll(float dx, float dy){
    for (Alien* alien : aliens){
        alien->move(dx, dy);
    }

}

int AlienController::getAlienCount() const{
    return countingAliens;
}

bool AlienController::hasReachedBottom(const GameEngine& engine) const{
    for(auto& a : aliens){
        if(a->getY() + a->getHeight() >= engine.getHeight()){
            return true;
        }
    }
    return false;
}

void AlienController::setBottomReachedHandler(
    std::function<void()> handler){

    bottomReachedHandler = handler;
}
#include "AlienController.h"
#include "Alien.h"
#include <memory>
#include "GameEngine.h" // men vi kanske kommer ha global variabel för fönstrets width??
#include <algorithm>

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
}}


void AlienController::createAliens(GameEngine& engine){
    SDL_Texture* alienPicture = engine.loadTexture("resources/images/laser.png"); //ändra bilden sedan
    for (int i = 0; i < 2; i++){
        for (int j = 0; j < 4; j++){
            int xPos = 0 + j * 15; //startX + j x * avstånd
            int yPos = 0 + i * 15;
            std::unique_ptr<Alien> a1 = std::make_unique<Alien>(xPos, yPos, 10, 10, alienPicture); // hitta bild för alien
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
#include "AlienController.h"
#include "Alien.h"
#include <memory>
#include "GameEngine.h" // men vi kanske kommer ha global variabel för fönstrets width??
#include <algorithm>

AlienController::AlienController(float speed, float dropDistance)
    :speed(speed), dropDistance(dropDistance){}

void AlienController::update(GameEngine& engine){
    // använd wouldHitEdge och moveAll metods

    if (!aliens.empty()){
    
    float max_X = aliens[0]->getX();
    float min_X = aliens[0]->getX();
    

    for (auto& alien: aliens){
        if ((max_X < alien->getX() + alien->getWidth())){
            max_X = alien->getX() + alien->getWidth();
            
        }
        if(min_X > alien -> getX()){
            min_X = alien -> getX();
        }}


        if (max_X >= engine.getWidth()){
            direction = -1;
            
        }else if (min_X <= 0){
            direction = 1;
        }
        
    

    for (auto& alien: aliens){
        alien->move(speed * direction, 0);

    }
}
}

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
}

bool AlienController::wouldHitEdge(float dx, GameEngine& engine) const{


}

void AlienController::moveAll(float dx, float dy){


}
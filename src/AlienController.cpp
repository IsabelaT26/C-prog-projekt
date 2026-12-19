#include "AlienController.h"

void AlienController::update(){
    //gå bara i en direction, ska Engine kolla när de nuddar ena sida och ändra direction? men metoden
    //behöver nog också veta när ska man sluta gå i en direction

    for (auto& alien: aliens){
        alien.move(speed * direction, 0);
    }



}

void AlienController::createAliens(GameEngine& engine){


}
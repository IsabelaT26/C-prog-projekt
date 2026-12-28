#include "Game.h"
#include <iostream>
#include <exception>
#include <cstdlib>

int main(){
    try {
        Game game;
        game.run();
    }catch(const std::exception& e){
        std::cerr << "Game error: " << e.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
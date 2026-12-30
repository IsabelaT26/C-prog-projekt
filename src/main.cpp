#include "Game.h"
#include <iostream>
#include <exception>
#include <cstdlib>
#include <SDL3/SDL_main.h>
#include <string>

int main(int argc, char* argv[]){
    try {
        bool smokeTest = argc > 1 &&
                 std::string(argv[1]) == "--smoke-test";

Game game;
game.run(smokeTest ? 120 : 0);
    }catch(const std::exception& e){
        std::cerr << "Game error: " << e.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
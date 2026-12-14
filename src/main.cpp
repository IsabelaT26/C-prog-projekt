#include <SDL3/SDL.h>
#include "GameEngine.h"
#include "Constants.h"
#include <iostream>

int main()
{

    engine.setBackgroundImage(constants::background_str);

    std::cout << "Height: " << engine.getHeight() <<"\n widht: " << engine.getWidth() ;
   
    engine.run();
    
    return 0;
}
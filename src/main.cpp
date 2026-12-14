#include <SDL3/SDL.h>
#include "GameEngine.h"
#include "Constants.h"

int main()
{

    engine.setBackgroundImage(constants::background_str);
   
    engine.run();
    
    return 0;
}
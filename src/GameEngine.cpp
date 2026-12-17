#include "GameEngine.h"
#include <cstdio>
#include "Constants.h"
#include <iostream>
#include <cstddef>

GameEngine::GameEngine(int width, int height){
    this->width = width;
    this-> height = height;
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
    }
    window = SDL_CreateWindow("GUIExempel", width, height,0);
    if (!window){
        std::cerr << "Error 0: " << SDL_GetError() << std::endl;
        std::exit(EXIT_FAILURE);
    }
    renderer = SDL_CreateRenderer(window, NULL);
    if (!renderer){
        SDL_DestroyWindow(window);
        std::cerr << "Error 1: " << SDL_GetError() << std::endl;
        std::exit(EXIT_FAILURE);
    }
}

GameEngine::~GameEngine(){
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void GameEngine::run(){
    running = true;
        while (running){
           processEvents();
        
            if(running){
                applySpriteChanges();
                render();
            }
        } // while running
}

bool GameEngine::setBackgroundImage(const std::string& imagePath){
    SDL_Texture* image = IMG_LoadTexture(renderer, imagePath.c_str());
    if (!image) {
        std::cerr << "Could not load background " << imagePath
                  << ": " << SDL_GetError() << '\n';
        return false;
    }

    SDL_DestroyTexture(background);
    background = image;
    return true;
}

void GameEngine::processEvents(){
     SDL_Event event;
            while (SDL_PollEvent(&event)){
                switch (event.type){
                    case SDL_EVENT_QUIT:
                        stop();
                        break;
                    case SDL_EVENT_KEY_DOWN:
                    //if kollar om man trycker på en key länge
                    if (event.key.repeat){
                        break;
                    }
                    
                    if (event.key.key == SDLK_LEFT){
                       // player.moveLeft(); ska man skicka bara till Player eller alla Sprites??
                    } // vänster
                    if (event.key.key == SDLK_RIGHT){
                        //player.moveRight();
                    } // höger
                    if (event.key.key == SDLK_SPACE){
                        //player.shoot();
                    }
                    break;


                } // switch
            } // while event
}

void GameEngine::render(){
    SDL_SetRenderDrawColor(renderer, 45, 20, 75, 255);
    SDL_RenderClear(renderer);

    if (background && !SDL_RenderTexture(renderer, background, nullptr, nullptr)) {
            std::cerr << "Could not draw background: " << SDL_GetError() << '\n';
    }

    for(const auto& s :sprites){
        s->draw(renderer);
    }

    
     SDL_RenderPresent(renderer);
}

void GameEngine::stop(){
    running = false; 
}

int GameEngine::getWidth() const{
    return width;
}

int GameEngine::getHeight() const{
    return height;
}

void GameEngine::addSprite(spritePointer sprite) {
    pendingAdditions.push_back(std::move(sprite));
}

void GameEngine::removeSprite(Sprite& sprite){
    pendingRemovals.push_back(&sprite);
}

void GameEngine::applySpriteChanges(){
    for(auto& spr : pendingAdditions){
        sprites.push_back(std::move(spr));
    }
    pendingAdditions.clear();

    for(Sprite* spr : pendingRemovals){
        for(int pos = 0; pos < sprites.size(); pos++){
            auto iter = sprites.begin() + pos;
            if (spr == iter->get()) {
                sprites.erase(iter);
                break;
            }
        } 
    } 
            pendingRemovals.clear();
    
}

SDL_Texture* GameEngine::loadTexture(const std::string& imagePath) {
    auto existing = textures.find(imagePath);
    if (existing != textures.end()) {
        return existing->second;
    }

    SDL_Texture* image = IMG_LoadTexture(renderer, imagePath.c_str());
    if (!image) {
        std::cerr << "Could not load texture " << imagePath
                  << ": " << SDL_GetError() << '\n';
        return nullptr;
    }

    textures.emplace(imagePath, image);
    return image;
}



GameEngine engine{constants::gScreenWidth, constants::gScreenHeight};
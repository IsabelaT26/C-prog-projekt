#include "GameEngine.h"
#include <cstdio>
#include "Constants.h"
#include <iostream>
#include <cstddef>
#include <algorithm>
#include <cstdlib>
#include <utility>

GameEngine::GameEngine(int width, int height){
    this->width = width;
    this->height = height;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL_Init: " << SDL_GetError() << std::endl;
        std::exit(EXIT_FAILURE);
    }

    if (!TTF_Init()) {
        std::cerr << "TTF_Init: " << SDL_GetError() << std::endl;
        SDL_Quit();
        std::exit(EXIT_FAILURE);
    }

    window = SDL_CreateWindow("GUIExempel", width, height, 0);

    if (!window){
        std::cerr << "Error 0: " << SDL_GetError() << std::endl;
        TTF_Quit();
        SDL_Quit();
        std::exit(EXIT_FAILURE);
    }

    renderer = SDL_CreateRenderer(window, nullptr);

    if (!renderer){
        std::cerr << "Error 1: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        std::exit(EXIT_FAILURE);
    }
}

GameEngine::~GameEngine(){
    TTF_CloseFont(font);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    TTF_Quit();
    SDL_Quit();
}

void GameEngine::run(int maxFrames){
    running = true;
    applySpriteChanges();
    int frames = 0;
        while (running){
           processEvents();
        
            if(running){
                if(!paused){
                    updateUpdatables();
                    updateSprites();
                    checkCollisions();
                }
                applySpriteChanges();
                render();
                if (maxFrames > 0 && ++frames >= maxFrames){
    stop();
}
                SDL_Delay(16);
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

bool GameEngine::setFont(const std::string& fontPath, float fontSize){
    TTF_Font* newFont = TTF_OpenFont(fontPath.c_str(), fontSize);
    if(!newFont){
        std::cerr << "Could not load font " << fontPath
                  << ": " << SDL_GetError() << '\n';
        return false;
    }

    TTF_CloseFont(font);
    font = newFont;
    return true;
}

void GameEngine::processEvents(){
     SDL_Event event;
            while (SDL_PollEvent(&event)){
                if(paused && event.type != SDL_EVENT_QUIT){
                    continue;
                }

                switch (event.type){
                    case SDL_EVENT_QUIT:
                        stop();
                        break;
                    case SDL_EVENT_KEY_DOWN:
                        if (event.key.repeat) {
                            break;
                        }
                        for(auto& sprite: sprites){
                            sprite->onKeyDown(event.key.key, *this);
                        }
                        break;
                    case SDL_EVENT_KEY_UP:
                        for(auto& sprite: sprites){
                            sprite-> onKeyUp(event.key.key, *this);
                        }
                        break;   
                    case SDL_EVENT_MOUSE_BUTTON_DOWN:
                        for(auto& sprite: sprites){
                            sprite-> onMouseDown(event.button.button,event.button.x, event.button.y, *this);
                        }
                        break;
                    case SDL_EVENT_MOUSE_BUTTON_UP:
                        for(auto& sprite: sprites){
                            sprite-> onMouseUp(event.button.button,event.button.x, event.button.y, *this);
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

    for(const auto& s : sprites){
        s->draw(renderer);
    }

    if(overlayRenderer){
        overlayRenderer(*this);
    }

    SDL_RenderPresent(renderer);
}

void GameEngine::stop(){
    running = false; 
}

void GameEngine::pause(){
    paused = true;
}

void GameEngine::resume(){
    paused = false;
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

void GameEngine::updateSprites(){
    for(auto& sprite : sprites){
        sprite->update(*this);
    }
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

void GameEngine::addUpdatable(updatablePtr item){
    updatables.push_back(std::move(item));
}

void GameEngine::updateUpdatables(){
    for(auto& u : updatables){
        u->update(*this);
    }
}

void GameEngine::checkCollisions(){
    if(!collisionHandler){
        return;
    }

    for(std::size_t i = 0; i < sprites.size(); i++){
        for(std::size_t j = i + 1; j < sprites.size(); j++){

            if(isPendingRemoval(sprites[i].get())){
                break;
            }

            if(isPendingRemoval(sprites[j].get())){
                continue;
            }

            if(sprites[i]->overlaps(*sprites[j])){
                collisionHandler(*sprites[i], *sprites[j]);

            }
        }
    }
}

bool GameEngine::isPendingRemoval(Sprite* spritePtr) const {
    return std::find(pendingRemovals.begin(),
                     pendingRemovals.end(),
                     spritePtr) != pendingRemovals.end();
}


void GameEngine::setCollisionHandler(std::function<void(Sprite&, Sprite&)> handler){
    collisionHandler = std::move(handler);
}

void GameEngine::setOverlayRenderer(std::function<void(GameEngine&)> newOverlayRenderer){
    overlayRenderer = std::move(newOverlayRenderer);
}

void GameEngine::drawText(const std::string& text, float x, float y){
    if(!font){
        return;
    }
    SDL_Color white = {255, 255, 255, 255};
    SDL_Surface* surface = TTF_RenderText_Blended(font, text.c_str(),0, white);
    if(!surface){
        std::cerr << "Couldnt create surface \n";
        return;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if(!texture){
        std::cerr << "Couldnt create texture \n";
        SDL_DestroySurface(surface);
        return;
    }

    SDL_FRect rect = {x, y, static_cast<float>(surface->w), static_cast<float>(surface->h)};

    SDL_RenderTexture(renderer, texture, nullptr, &rect);
    SDL_DestroySurface(surface);
    SDL_DestroyTexture(texture);
}

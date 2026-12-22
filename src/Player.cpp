#include "Player.h"
#include "GameEngine.h"
#include "Laser.h"
#include "Constants.h"

Player::Player(float x, float y, float width, float height, SDL_Texture* image)
    : Sprite(x, y, width, height, image)
{}
void Player::onKeyLeft(){
    setX(getX() - speed);
}
void Player::onKeyRight(){
    setX(getX() + speed);
}


void Player::shoot(GameEngine& engine) {
    if (SDL_Texture* image = engine.loadTexture(constants::laser_img_str)) {
        engine.addSprite(std::make_unique<Laser>(*this, image));
    }
}

void Player::update(GameEngine& engine){

}
void Player::onKeyDown(SDL_Keycode key, GameEngine& engine){
                    if (key == SDLK_LEFT){
                        onKeyLeft(); 
                    } // vänster
                    if (key == SDLK_RIGHT){
                        onKeyRight();
                    } // höger
                    if (key == SDLK_SPACE){
                        shoot(engine);
                    }
                    


}
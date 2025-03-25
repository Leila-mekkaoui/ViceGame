#include "Player.h"
#include <SDL2/SDL_image.h>

Player::Player() {
    position.x = 100;
    position.y = 100;
    position.w = 32;
    position.h = 32;
    texture = nullptr;
}

Player::~Player() {
    if (texture) {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }
}

void Player::handleInput() {
    const Uint8* keys = SDL_GetKeyboardState(NULL);
    if (keys[SDL_SCANCODE_UP]) position.y -= 5;
    if (keys[SDL_SCANCODE_DOWN]) position.y += 5;
    if (keys[SDL_SCANCODE_LEFT]) position.x -= 5;
    if (keys[SDL_SCANCODE_RIGHT]) position.x += 5;
}

void Player::update() {
    // Ajoute ici la logique de collision ou autre
}

void Player::render(SDL_Renderer* renderer) {
    if (texture) {
        SDL_RenderCopy(renderer, texture, NULL, &position);
    }
}

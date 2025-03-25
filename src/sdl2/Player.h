#ifndef PLAYER_H
#define PLAYER_H

#include <SDL2/SDL.h>

class Player {
public:
    Player();
    ~Player();
    void handleInput();
    void update();
    void render(SDL_Renderer* renderer);

private:
    SDL_Rect position;
    SDL_Texture* texture;
};

#endif


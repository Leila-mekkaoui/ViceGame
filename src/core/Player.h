#ifndef _PLAYER_H
#define _PLAYER_H

#include <SDL2/SDL.h>

class Player
{
private:
    SDL_Rect position;

public:
    Player();

    int getX() const { return position.x; }
    int getY() const { return position.y; }

    void moveLeft(const Terrain &ter);
    void moveRight(const Terrain &ter);
    void moveUp(const Terrain &ter);
    void moveDown(const Terrain &ter);
};

#endif


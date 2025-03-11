#ifndef _PLAYER_H
#define _PLAYER_H

#include "Map.h"

class Player
{
private:
    int x, y;  // Position du joueur

public:
    Player();  // Constructeur

    int getX() const;  // Accesseur pour la position X
    int getY() const;  // Accesseur pour la position Y

    void moveLeft(Map& map);
    void moveRight(Map& map);
    void moveUp(Map& map);
    void moveDown(Map& map);
    void printPosition() const;  // Affiche la position du joueur
};

#endif

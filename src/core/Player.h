#ifndef PLAYER_H
#define PLAYER_H
#include "Map.h"

class Player {
public:
    Player();

    void gauche(const Map &m);
    void droite(const Map &m);
    void haut(const Map &m);
    void bas(const Map &m);

    int getX() const;
    int getY() const;
    
    void teleportToOppositeDoor(const Map &m); 
/*
    void move(char direction);
    void render() const;*/

private:
    int x, y;
    bool isDead = false;
};

inline int Player::getX() const {
    return x;
}

inline int Player::getY() const {
    return y;
}

#endif



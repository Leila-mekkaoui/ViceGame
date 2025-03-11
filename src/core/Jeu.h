#ifndef _JEU_H
#define _JEU_H

#include "Terrain.h"
#include "Player.h"

class Jeu
{
private:
    Terrain ter;
    Player player;

public:
    Jeu();

    const Terrain& getConstTerrain() const;
    const Player& getConstPlayer() const;

    void actionsAutomatiques();
    bool actionClavier(const char touche);
};

inline const Terrain& Jeu::getConstTerrain() const { return ter; }
inline const Player& Jeu::getConstPlayer() const { return player; }

#endif


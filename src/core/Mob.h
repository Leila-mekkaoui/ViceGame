/**
@brief Module gérant un Mob
@file BossIA.h
@date 2025/04/02
*/

#ifndef _MOB_H
#define _MOB_H

#include "Map.h"
#include "Player.h"
#include <stdlib.h>

/**
@brief Un Mob = sa position 2D
*/
class Mob
{

private:
    int m_x;
    int m_y;
    int m_dir;
    int m_moveCounter; // Counter to control movement speed
    static const int MOVE_DELAY = 3; // Delay between moves


public:
    Mob();
    Mob(int x, int y); // Constructeur avec position initiale


    int getX() const;
    int getY() const;

    void moveToPlayer(const Map &map, const Player &player); //< \brief bouge en direction du joueur
    void moveAuto(const Map &map);  

};

#endif

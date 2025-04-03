/**
@brief Module gérant un Boss
@file BossIA.h
@date 2025/04/02
*/

#ifndef _BOSSIA_H
#define _BOSSIA_H

#include "Map.h"
#include "Player.h"
#include <stdlib.h>

/**
@brief Un Boss = sa position 2D
*/
class BossIA
{

private:
    int m_x;
    int m_y;
    int m_dir;
    int m_moveCounter; // Counter to control movement speed
    static const int MOVE_DELAY = 3; // Delay between moves
    int life;
    int maxLife;
    bool defeated;

public:
    BossIA();
    BossIA(int x, int y); // Constructeur avec position initiale


    void moveLeft(const Map &map);
    void moveRight(const Map &map);
    void moveUp(const Map &map);
    void moveDown(const Map &map);

    int getX() const;
    int getY() const;

    void moveToPlayer(const Map &map, const Player &player); //< \brief bouge en direction du joueur
    void moveAuto(const Map &map);  
    
    void setLife(int l);
    int getLife() const;
    void setMaxLife(int l);
    int getMaxLife() const;
    bool isDefeated() const;
    void setDefeated(bool d);

};

#endif


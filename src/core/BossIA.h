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
class Boss
{

private:
    int m_x;
    int m_y;
    int m_dir;
    int m_moveCounter; // Counter to control movement speed
    static const int MOVE_DELAY = 3; // Delay between moves

public:
    Boss();

    void moveLeft(const Map &map);
    void moveRight(const Map &map);
    void moveUp(const Map &map);
    void moveDown(const Map &map);

    int getX() const;
    int getY() const;

    void moveToPlayer(const Map &map, const Player &player); //< \brief bouge en direction du joueur
    void moveAuto(const Map &map);                          //< \brief bouge automatiquement
};

inline void Boss::moveLeft(const Map &map)
{
    if (map.estPositionPersoValide(m_x - 1, m_y)) // Correction de isPositionValid
        m_x--;
}

inline void Boss::moveRight(const Map &map)
{
    if (map.estPositionPersoValide(m_x + 1, m_y)) // Correction de isPositionValid
        m_x++;
}

inline void Boss::moveUp(const Map &map)
{
    if (map.estPositionPersoValide(m_x, m_y + 1)) // Remplacement de t par map
        m_y++;
}

inline void Boss::moveDown(const Map &map)
{
    if (map.estPositionPersoValide(m_x, m_y - 1)) // Remplacement de t par map
        m_y--;
}

inline int Boss::getX() const { return m_x; }

inline int Boss::getY() const { return m_y; }

#endif


#include "BossIA.h"
#include <stdlib.h>

Boss::Boss() : m_x(1), m_y(1), m_dir(0)
{
}

void Boss::moveToPlayer(const Map &map, const Player &player)
{
    int dx = player.getX() - m_x;
    int dy = player.getY() - m_y;

    if (dx > 0)
        dx = 1;
    if (dx < 0)
        dx = -1;
    if (dy > 0)
        dy = 1;
    if (dy < 0)
        dy = -1;

    if (map.estPositionPersoValide(m_x + dx, m_y + dy))
    {
        m_x += dx;
        m_y += dy;
    }
    
}

void Boss::moveAuto(const Map &map)
{
    int dx[4] = {1, 0, -1, 0};
    int dy[4] = {0, 1, 0, -1};
    int xtmp, ytmp;

    xtmp = m_x + dx[m_dir];
    ytmp = m_y + dy[m_dir];

    if (map.estPositionPersoValide(xtmp, ytmp))
    {
        m_x = xtmp;
        m_y = ytmp;
    }
    else
    {
        m_dir = rand() % 4; // Change de direction aléatoirement
    }
}

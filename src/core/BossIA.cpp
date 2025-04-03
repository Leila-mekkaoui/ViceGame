#include "BossIA.h"
#include <stdlib.h>

Boss::Boss() : m_x(1), m_y(1), m_dir(0), m_moveCounter(0)
{
}

void Boss::moveToPlayer(const Map &map, const Player &player)
{
    if (m_moveCounter < MOVE_DELAY)
    {
        m_moveCounter++;
        return; // Skip movement until delay is reached
    }
    m_moveCounter = 0; // Reset counter after moving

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

    // Try moving directly towards the player
    if (map.estPositionPersoValide(m_x + dx, m_y + dy))
    {
        m_x += dx;
        m_y += dy;
    }
    else
    {
        // Try alternative directions if blocked
        if (dx != 0 && map.estPositionPersoValide(m_x + dx, m_y))
        {
            m_x += dx;
        }
        else if (dy != 0 && map.estPositionPersoValide(m_x, m_y + dy))
        {
            m_y += dy;
        }
        else if (map.estPositionPersoValide(m_x - dx, m_y)) // Opposite X direction
        {
            m_x -= dx;
        }
        else if (map.estPositionPersoValide(m_x, m_y - dy)) // Opposite Y direction
        {
            m_y -= dy;
        }
    }
}

void Boss::moveAuto(const Map &map)
{
    if (m_moveCounter < MOVE_DELAY)
    {
        m_moveCounter++;
        return; // Skip movement until delay is reached
    }
    m_moveCounter = 0; // Reset counter after moving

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

void Boss::setLife(int l)
{
    life = l;
}
int Boss::getLife() const
{
    return life;
}
void Boss::setMaxLife(int l)
{
    maxLife = l;
}
int Boss::getMaxLife() const
{
    return maxLife;
}
bool Boss::isDefeated() const
{
    return defeated;
}
void Boss::setDefeated(bool d)
{
    defeated = d;
}   
void Boss::moveLeft(const Map &map)
{
    if (map.estPositionPersoValide(m_x - 1, m_y))
    {
        m_x--;
    }
}
void Boss::moveRight(const Map &map)
{
    if (map.estPositionPersoValide(m_x + 1, m_y))
    {
        m_x++;
    }
}
void Boss::moveUp(const Map &map)
{
    if (map.estPositionPersoValide(m_x, m_y - 1))
    {
        m_y--;
    }
}
void Boss::moveDown(const Map &map)
{
    if (map.estPositionPersoValide(m_x, m_y + 1))
    {
        m_y++;
    }
}

int Boss::getX() const
{
    return m_x;
}
int Boss::getY() const
{
    return m_y;
}
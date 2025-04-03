#include "BossIA.h"
#include <stdlib.h>





BossIA::BossIA() : m_x(1), m_y(1), m_dir(0), m_moveCounter(0){}

BossIA::BossIA(int x, int y) : m_x(x), m_y(y), m_dir(0), m_moveCounter(0){}






void BossIA::moveToPlayer(const Map &map, const Player &player)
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

void BossIA::moveAuto(const Map &map)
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
    bool tempvalide = false;
    tempvalide = tempvalide || map.estPositionPersoValide(m_x + dy[m_dir], m_y + dx[m_dir]);
    tempvalide = tempvalide || map.estPositionPersoValide(m_x - dy[m_dir], m_y + dx[m_dir]);
    tempvalide = tempvalide || map.estPositionPersoValide(m_x + dy[m_dir], m_y - dx[m_dir]);
    tempvalide = tempvalide || map.estPositionPersoValide(m_x - dy[m_dir], m_y - dx[m_dir]);
    tempvalide = tempvalide || !(map.estPositionPersoValide(m_x + dx[m_dir], m_y + dy[m_dir]));
    if (tempvalide == true)
    {
        m_dir = rand() % 4;
    }
}







void BossIA::setLife(int L)
{
    life = L;
}
int BossIA::getLife() const
{
    return life;
}
void BossIA::setMaxLife(int L)
{
    maxLife = L;
}
int BossIA::getMaxLife() const
{
    return maxLife;
}
bool BossIA::isDefeated() const
{
    return defeated;
}
void BossIA::setDefeated(bool d)
{
    defeated = d;
}   








int BossIA::getX() const
{
    return m_x;
}
int BossIA::getY() const
{
    return m_y;
}
#include "Mob.h"
#include <stdlib.h>
#include <iostream>
using namespace std;


Mob::Mob() : m_x(1), m_y(1), m_dir(0), m_moveCounter(0){}

Mob::Mob(int x, int y) : m_x(x), m_y(y), m_dir(0), m_moveCounter(0){}


int Mob::getX() const
{
    return m_x;
}
int Mob::getY() const
{
    return m_y;
}

void Mob::setX(int x){
    m_x = x;
}

void Mob::setY(int y){
    m_y = y;
}




void Mob::moveToPlayer(const Map &map, const Player &player)
{
    if (m_moveCounter < MOVE_DELAY)
    {
        m_moveCounter++;
        return; 
    }
    m_moveCounter = -6;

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

    if (map.isPlayerPositionValid(m_x + dx, m_y + dy))
    {
        m_x += dx;
        m_y += dy;
    }
    else
    {
        if (dx != 0 && map.isPlayerPositionValid(m_x + dx, m_y))
        {
            m_x += dx;
        }
        else if (dy != 0 && map.isPlayerPositionValid(m_x, m_y + dy))
        {
            m_y += dy;
        }
        else if (map.isPlayerPositionValid(m_x - dx, m_y))
        {
            m_x -= dx;
        }
        else if (map.isPlayerPositionValid(m_x, m_y - dy))
        {
            m_y -= dy;
        }
    }
}

void Mob::moveToPosition(const Map &map, int x, int y)
{
    if (m_moveCounter < MOVE_DELAY)
    {
        m_moveCounter++;
        return;
    }
    m_moveCounter = 0;

    int dx = x - m_x;
    int dy = y - m_y;

    if (dx != 0 || dy != 0)
    {
        if (dx > 0) {
            m_x++;
        }
        else if (dx < 0) {
            m_x--; 
        }

        if (dy > 0) {
            m_y++;
        }
        else if (dy < 0) {
            m_y--;
        }
    }
}



void Mob::moveAuto(const Map &map)
{
    if (m_moveCounter < MOVE_DELAY)
    {
        m_moveCounter++;
        return; 
    }
    m_moveCounter = 0; 

    int dx[4] = {1, 0, -1, 0};
    int dy[4] = {0, 1, 0, -1};
    int xtmp, ytmp;

    xtmp = m_x + dx[m_dir];
    ytmp = m_y + dy[m_dir];
    if (map.isPlayerPositionValid(xtmp, ytmp))
    {
        m_x = xtmp;
        m_y = ytmp;
    }
    bool tempvalide = false;
    tempvalide = tempvalide || map.isPlayerPositionValid(m_x + dy[m_dir], m_y + dx[m_dir]);
    tempvalide = tempvalide || map.isPlayerPositionValid(m_x - dy[m_dir], m_y + dx[m_dir]);
    tempvalide = tempvalide || map.isPlayerPositionValid(m_x + dy[m_dir], m_y - dx[m_dir]);
    tempvalide = tempvalide || map.isPlayerPositionValid(m_x - dy[m_dir], m_y - dx[m_dir]);
    tempvalide = tempvalide || !(map.isPlayerPositionValid(m_x + dx[m_dir], m_y + dy[m_dir]));
    if (tempvalide == true)
    {
        m_dir = rand() % 4;
    }
}

void Mob::setIsThere(bool val)
{
    isThere = val;
}

bool Mob::getIsThere() const
{
    return isThere;
}

void Mob::testRegressionMob() {
    cout << "=== Début des tests de régression de Mob ===" << endl;

    // Test initialisation
    cout << "Test initialisation : ";
    Mob mob1;
    if (mob1.getX() == 1 && mob1.getY() == 1 && !mob1.getIsThere()) {
        cout << "OK" << endl;
    } else {
        cout << "Erreur à l'initialisation" << endl;
    }

    // Test constructeur avec paramètres
    cout << "Test constructeur avec paramètres : ";
    Mob mob2(5, 10);
    if (mob2.getX() == 5 && mob2.getY() == 10) {
        cout << "OK" << endl;
    } else {
        cout << "Erreur constructeur avec paramètres" << endl;
    }

    // Test setters et getters
    cout << "Test setters et getters : ";
    mob2.setX(7);
    mob2.setY(8);
    mob2.setIsThere(true);
    if (mob2.getX() == 7 && mob2.getY() == 8 && mob2.getIsThere()) {
        cout << "OK" << endl;
    } else {
        cout << "Erreur setters/getters" << endl;
    }

    // Test déplacement automatique
    cout << "Test déplacement automatique : ";
    Map map; // Assurez-vous que Map est correctement initialisé
    mob2.moveAuto(map);
    if (map.isPlayerPositionValid(mob2.getX(), mob2.getY())) {
        cout << "OK" << endl;
    } else {
        cout << "Erreur déplacement automatique" << endl;
    }

    // Test déplacement vers une position
    cout << "Test déplacement vers une position : ";
    int targetX = 10, targetY = 10;
    int i;

    for (i = 0; i < 20; ++i) {
        mob2.moveToPosition(map, targetX, targetY);

        if (mob2.getX() == targetX && mob2.getY() == targetY) {
            break;
        }
    }

    if (mob2.getX() == targetX && mob2.getY() == targetY) {
        cout << "OK - Mob a atteint la position en " << i << " étapes" << endl;
    } else {
        cout << "ERREUR - Mob n'a pas atteint la position cible (" 
            << mob2.getX() << "," << mob2.getY() << ") au lieu de (" 
            << targetX << "," << targetY << ")" << endl;
    }

    cout << "Test déplacement vers le joueur : ";
    Player player;
    player.setX(15);
    player.setY(15);

    bool reachedPlayer = false;

    for (i = 0; i < 20; i++) {
        mob2.moveToPlayer(map, player);
        
        if (mob2.getX() == player.getX() && mob2.getY() == player.getY()) {
            reachedPlayer = true;
            break;
        }
    }

    if (reachedPlayer) {
        cout << "OK - Mob a atteint le joueur en " << i << " étapes" << endl;
    } else {
        int dx = abs(mob2.getX() - player.getX());
        int dy = abs(mob2.getY() - player.getY());
        cout << "ERREUR - Mob n'a pas atteint le joueur après " << 20 
            << " étapes (distance restante: " << dx << "," << dy;
    }

    cout << "=== Fin des tests de régression de Mob ===" << endl;
}
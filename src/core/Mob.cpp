#include "Mob.h"
#include <stdlib.h>
#include <iostream>
#include <cassert>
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




void Mob::moveToPlayer(const Map &map, const Player &player, const Mob &m1, const Mob &m2)
{
    if (m_moveCounter < MOVE_DELAY)
    {
        m_moveCounter++;
        return; 
    }
    m_moveCounter = -10;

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


    if (map.isPlayerPositionValid(m_x + dx, m_y + dy) && !(m1.getX()==m_x+dx && m1.getY()==m_y+dy) && !(m2.getX()==m_x+dx && m2.getY()==m_y+dy))
    {
        m_x += dx;
        m_y += dy;
    }
    else
    {
        if (dx != 0 && map.isPlayerPositionValid(m_x + dx, m_y) && !(m1.getX()==m_x+dx && m1.getY()==m_y) && !(m2.getX()==m_x+dx && m2.getY()==m_y))
        {
            m_x += dx;
        }
        else if (dy != 0 && map.isPlayerPositionValid(m_x, m_y + dy) && !(m1.getX()==m_x && m1.getY()==m_y+dy) && !(m2.getX()==m_x && m2.getY()==m_y+dy))
        {
            m_y += dy;
        }
        else if (map.isPlayerPositionValid(m_x - dx, m_y) && !(m1.getX()==m_x-dx && m1.getY()==m_y) && !(m2.getX()==m_x-dx && m2.getY()==m_y))
        {
            m_x -= dx;
        }
        else if (map.isPlayerPositionValid(m_x, m_y - dy) && !(m1.getX()==m_x && m1.getY()==m_y-dy) && !(m2.getX()==m_x && m2.getY()==m_y-dy))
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

//---------------------TEST DE REGRESSION-----------------------

void Mob::testRegressionMob() {
    cout << "---------- Début des tests de régression pour Mob ----------" << endl;
    
    // Test 1: Initialisation
    cout << "Test 1: Initialisation..." << endl;
    Mob mob1;
    assert(mob1.getX() == 1 && mob1.getY() == 1);
    assert(!mob1.getIsThere());
    cout << "Test 1 réussi" << endl;

    // Test 2: Constructeur avec paramètres
    cout << "Test 2: Constructeur avec paramètres..." << endl;
    Mob mob2(5, 10);
    assert(mob2.getX() == 5 && mob2.getY() == 10);
    cout << "Test 2 réussi" << endl;

    // Test 3: Setters et getters
    cout << "Test 3: Setters et getters..." << endl;
    mob2.setX(7);
    mob2.setY(8);
    mob2.setIsThere(true);
    assert(mob2.getX() == 7 && mob2.getY() == 8);
    assert(mob2.getIsThere());
    cout << "Test 3 réussi" << endl;

    // Test 4: Déplacement automatique
    cout << "Test 4: Déplacement automatique..." << endl;
    Map map;
    mob2.moveAuto(map);
    assert(map.isPlayerPositionValid(mob2.getX(), mob2.getY()));
    cout << "Test 4 réussi" << endl;

    // Test 5: Déplacement vers une position
    cout << "Test 5: Déplacement vers une position..." << endl;
    int targetX = 10, targetY = 10;
    int steps = 0;
    const int maxSteps = 20;

    while (steps < maxSteps && (mob2.getX() != targetX || mob2.getY() != targetY)) {
        mob2.moveToPosition(map, targetX, targetY);
        steps++;
    }

    assert(mob2.getX() == targetX && mob2.getY() == targetY);
    cout << "Test 5 réussi - Mob a atteint la position en " << steps << " étapes" << endl;

    // Test 6: Validation des positions
    cout << "Test 6: Validation des positions..." << endl;
    Mob mob3(-1, -1);
    assert(!map.isPlayerPositionValid(mob3.getX(), mob3.getY()));
    cout << "Test 6 réussi" << endl;

    cout << "---------- Tous les tests de régression ont réussi ----------" << endl;
}
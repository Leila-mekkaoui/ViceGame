#include "Mob.h"
#include <stdlib.h>
#include <iostream>
#include <cassert>
using namespace std;

// constructeur par défaut  
Mob::Mob() : m_x(1), m_y(1), m_dir(0), m_moveCounter(0){}

// constructeur avec paramètres
Mob::Mob(int x, int y) : m_x(x), m_y(y), m_dir(0), m_moveCounter(0){}

// obtention de la position x et y
int Mob::getX() const
{
    return m_x;
}
int Mob::getY() const
{
    return m_y;
}

// définition de la position x et y
void Mob::setX(int x){
    m_x = x;
}
void Mob::setY(int y){
    m_y = y;
}

// déplacement vers le joueur
void Mob::moveToPlayer(const Map &map, const Player &player, const Mob &m1, const Mob &m2)
{
    // si le compteur de déplacement est inférieur à la valeur de déplacement
    while(m_moveCounter < MOVE_DELAY)
    {
        m_moveCounter++;
        return; 
    }
    // réinitialisation du compteur de déplacement
    m_moveCounter = -10;

    // différence entre la position x du joueur et la position x du mob
    int dx = player.getX() - m_x;
    // différence entre la position y du joueur et la position y du mob
    int dy = player.getY() - m_y;

    // si la différence en x est positive
    if (dx > 0)
        dx = 1;
    // si la différence en x est négative
    if (dx < 0)
        dx = -1;
    // si la différence en y est positive
    if (dy > 0)
        dy = 1;
    // si la différence en y est négative
    if (dy < 0)
        dy = -1;

    // si la position est valide et que le mob n'est pas sur la même case que le joueur et les autres mobs
    if (map.isPlayerPositionValid(m_x + dx, m_y + dy) && !(m1.getX()==m_x+dx && m1.getY()==m_y+dy) && !(m2.getX()==m_x+dx && m2.getY()==m_y+dy))
    {
        m_x += dx;
        m_y += dy;
    }

    // si la position n'est pas valide, on déplace le mob vers la droite ou la gauche ou le haut ou le bas
    else
    {
        
        if (dx != 0 && map.isPlayerPositionValid(m_x + dx, m_y) && !(m1.getX()==m_x+dx && m1.getY()==m_y) && !(m2.getX()==m_x+dx && m2.getY()==m_y))
        {
            m_x += dx; // déplacement vers la droite
        }
       
        else if (dy != 0 && map.isPlayerPositionValid(m_x, m_y + dy) && !(m1.getX()==m_x && m1.getY()==m_y+dy) && !(m2.getX()==m_x && m2.getY()==m_y+dy))
        {
            m_y += dy; // déplacement vers le bas
        }
        else if (map.isPlayerPositionValid(m_x - dx, m_y) && !(m1.getX()==m_x-dx && m1.getY()==m_y) && !(m2.getX()==m_x-dx && m2.getY()==m_y))
        {
            m_x -= dx; // déplacement vers la gauche
        }
        else if (map.isPlayerPositionValid(m_x, m_y - dy) && !(m1.getX()==m_x && m1.getY()==m_y-dy) && !(m2.getX()==m_x && m2.getY()==m_y-dy))
        {
            m_y -= dy; // déplacement vers le haut
        }
    }
}

// déplacement vers une position    
void Mob::moveToPosition(const Map &map, int x, int y)
{
    // si le compteur de déplacement est inférieur à la valeur de déplacement
    while (m_moveCounter < MOVE_DELAY)
    {
        m_moveCounter++;
        return;
    }
    // réinitialisation du compteur de déplacement
    m_moveCounter = 0;

    // différence entre la position x et la position x du mob
    int dx = x - m_x;
    // différence entre la position y et la position y du mob
    int dy = y - m_y;

    // si la différence en x ou y est non nulle
    if (dx != 0 || dy != 0)
    {
        if (dx > 0) {
            m_x++; // déplacement vers la droite
        }
        else if (dx < 0) {
            m_x--; // déplacement vers la gauche
        }

        if (dy > 0) {
            m_y++; // déplacement vers le bas
        }
        else if (dy < 0) {
            m_y--; // déplacement vers le haut
        }
    }
}

// déplacement automatique

void Mob::moveAuto(const Map &map){
    // si le compteur de déplacement est inférieur à la valeur de déplacement
    while (m_moveCounter < MOVE_DELAY)
    {
        m_moveCounter++;
        return; 
    }
    // réinitialisation du compteur de déplacement
    m_moveCounter = 0; 

    // tableau des déplacements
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
    // si le perso peut changer de direction
    if (tempvalide == true)
    {
        m_dir = rand() % 4; // changement de direction aléatoire
    }
}

// définition de la présence du mob
void Mob::setIsThere(bool val)
{
    isThere = val;
}

// obtention de la présence du mob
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
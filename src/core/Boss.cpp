#include "Boss.h"
#include <stdlib.h>
#include <iostream>

using namespace std;

Boss::Boss(){
    life = 0;
    maxLife = 0;
    defeated = false;
}

Boss::Boss(int L) : life(0), maxLife(L), defeated(false) {}

void Boss::setLife(int L)
{
    life = L;
}
int Boss::getLife() const
{
    return life;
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

//---------------------TEST DE REGRESSION-----------------------

void Boss::testRegressionBoss() {
    cout << "=== Début des tests de régression du Boss ===" << endl;

    cout << "Test initialisation : ";
    Boss boss1;
    if (boss1.getLife() == 0 && boss1.getMaxLife() == 0 && !boss1.isDefeated()) {
        cout << "OK" << endl;
    } else {
        cout << "Erreur à l'initialisation" << endl;
    }

    cout << "Test constructeur avec paramètre : ";
    Boss boss2(100);
    if (boss2.getMaxLife() == 100 && boss2.getLife() == 0) {
        cout << "OK" << endl;
    } else {
        cout << "Erreur constructeur avec paramètre" << endl;
    }

    cout << "Test setter et getter de vie : ";
    boss2.setLife(50);
    if (boss2.getLife() == 50) {
        cout << "OK" << endl;
    } else {
        cout << "Erreur setter/getter de vie" << endl;
    }

    cout << "Test setter et getter defeated : ";
    boss2.setDefeated(true);
    if (boss2.isDefeated()) {
        cout << "OK" << endl;
    } else {
        cout << "Erreur setter/getter defeated" << endl;
    }

    cout << "=== Fin des tests de régression du Boss ===" << endl;
}

#include "Boss.h"
#include <stdlib.h>
#include <iostream>
#include <cassert>

using namespace std;

// constructeur de Boss par défaut
Boss::Boss(){
    life = 0;
    maxLife = 0;
    defeated = false;
}

// constructeur de Boss avec paramètre
Boss::Boss(int L) : life(0), maxLife(L), defeated(false) {}

// change la vie du Boss
void Boss::setLife(int L)
{
    life = L;
}

// récupère la vie du Boss
int Boss::getLife() const
{
    return life;
}

// récupère la vie maximale du Boss
int Boss::getMaxLife() const
{
    return maxLife;
}

// vérifie si le Boss est vaincu
bool Boss::isDefeated() const
{
    return defeated;
}

// change le statut de défaite du Boss
void Boss::setDefeated(bool d)
{
    defeated = d;
}

//---------------------TEST DE REGRESSION-----------------------

void Boss::testRegressionBoss() {
    cout << "---------- Début des tests de régression pour Boss ----------" << endl;
    
    // Test 1: Initialisation
    cout << "Test 1: Initialisation..." << endl;
    Boss boss1;
    assert(boss1.getLife() == 0);
    assert(boss1.getMaxLife() == 0);
    assert(!boss1.isDefeated());
    cout << "Test 1 réussi" << endl;

    // Test 2: Constructeur avec paramètre
    cout << "Test 2: Constructeur avec paramètre..." << endl;
    Boss boss2(100);
    assert(boss2.getMaxLife() == 100);
    assert(boss2.getLife() == 0);
    cout << "Test 2 réussi" << endl;

    // Test 3: Gestion de la vie
    cout << "Test 3: Gestion de la vie..." << endl;
    boss2.setLife(50);
    assert(boss2.getLife() == 50);
    assert(boss2.getMaxLife() == 100);
    cout << "Test 3 réussi" << endl;

    // Test 4: État de défaite
    cout << "Test 4: État de défaite..." << endl;
    boss2.setDefeated(true);
    assert(boss2.isDefeated());
    
    boss2.setDefeated(false);
    assert(!boss2.isDefeated());
    cout << "Test 4 réussi" << endl;

    // Test 5: Limites de vie
    cout << "Test 5: Limites de vie..." << endl;
    boss2.setLife(-1);
    assert(boss2.getLife() == -1);  // Vérifie que les valeurs négatives sont acceptées
    
    boss2.setLife(200);
    assert(boss2.getLife() == 200);  // Vérifie que les valeurs supérieures à maxLife sont acceptées
    cout << "Test 5 réussi" << endl;

    cout << "---------- Tous les tests de régression ont réussi ----------" << endl;
}

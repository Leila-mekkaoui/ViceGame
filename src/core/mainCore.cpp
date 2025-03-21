#include <iostream>
#include "Player.h"
#include "Map.h"
#include "Jeu.h"

using namespace std;

int main(void){
    Player::testRegressionPlayer();
    Map::testRegressionMap();
    Jeu::testRegressionJeu();
    cout << "Tous les tests de régression ont été passés avec succès." << endl;
    return 0;
}
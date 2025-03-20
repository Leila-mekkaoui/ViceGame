#include <iostream>
#include "Player.h"
#include "Map.h"
#include "Jeu.h"

using namespace std;

int main(void){
    Player::testRegressionPlayer();
    Map::testRegressionMap();
    Jeu::testRegressionJeu();

    return 0;
}
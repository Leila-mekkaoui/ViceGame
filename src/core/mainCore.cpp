#include <iostream>
#include "Player.h"
#include "Map.h"
#include "Jeu.h"
#include "../sdl2/SDLJeu.h"
#include "../sdl2/SDLSprite.h"

using namespace std;

int main(){
    Player::testRegressionPlayer();
    Map::testRegressionMap();
    Jeu::testRegressionJeu();

    SDLJeu::testRegressionJeuSDL();
    SDLSprite::testRegressionSprite();

    cout << "Tous les tests de régression ont été passés avec succès." << endl;
    return 0;
}
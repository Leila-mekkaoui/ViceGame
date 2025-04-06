#include <iostream>
#include "Player.h"
#include "Map.h"
#include "Game.h"
#include "../sdl2/SDLGame.h"
#include "../sdl2/SDLSprite.h"

using namespace std;

int main(){
    Player::testRegressionPlayer();
    Map::testRegressionMap();
    Game::testRegressionJeu();

    SDLGame::testRegressionJeuSDL();
    SDLSprite::testRegressionSprite();

    cout << "Tous les tests de régression ont été passés avec succès." << endl;
    return 0;
}
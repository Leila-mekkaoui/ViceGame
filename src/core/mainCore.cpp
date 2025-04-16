#include <iostream>
#include "Player.h"
#include "Map.h"
#include "Game.h"
#include "../sdl2/SDLGame.h"
#include "../sdl2/SDLSprite.h"
#include "Mob.h"
#include "Boss.h"
#include "Dialogue.h"

using namespace std;

int main(){
    Player::testRegressionPlayer();
    Map::testRegressionMap();
    Game::testRegressionJeu();

    SDLGame::testRegressionJeuSDL();
    SDLSprite::testRegressionSprite();

    Mob mob;
    mob.testRegressionMob();

    Boss boss;
    boss.testRegressionBoss();

    Dialogue dialogue;
    dialogue.testRegressionDialogue();

    cout << "Tous les tests de régression ont été passés avec succès." << endl;
    return 0;
}
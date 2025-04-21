#include <iostream>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#include "winTxt.h"
#include "../core/Game.h"

void txtDisplay(WinTXT &window, const Game &game, const Map &map)
{  
    // Récupération des constantes
    const Player &player = game.getConstPly();
    const Mob &knight = game.getConstKnight();
    const Mob &skeleton = game.getConstSkeleton();
    const Mob &monster = game.getConstMonster();
    const Mob &guide = game.getConstGuide();
    const Mob &monsterFinal1 = game.getConstMonsterFinal1();
    const Mob &monsterFinal2 = game.getConstMonsterFinal2();
    const Mob &monsterFinal3 = game.getConstMonsterFinal3();
    const Boss &bossFinal = game.getConstBossFinal();

    // Nettoyage de la fenêtre
    window.clear();

    // Affichage de la vie
    window.print(0, 0, (char*)"Vie : ");
    for (int i = 0; i < player.getLives(); ++i)
    {
        window.print(6 + i, 0, 'c');
    }

    // Affichage de la map
    for (int x = 0; x < map.getDimX(); ++x)
        for (int y = 0; y < map.getDimY(); ++y)
            window.print(x, y+1, map.getXYasChar(x, y)); //affiche la map

    // Affichage du joueur
    window.print(player.getX(), player.getY()+1, 'P'); 

    // Affichage du guide
    // Affichage du guide
    if (game.getGuideExit()==false){
        window.print(guide.getX(), guide.getY()+1, 'G'); 
    }

    // Affichage des monstres
    if (game.getIndex() == 4){
        window.print(knight.getX(), knight.getY() + 1, 'B');
        window.print(skeleton.getX(), skeleton.getY() + 1, 'B');
        window.print(monster.getX(), monster.getY() + 1, 'B');
    }

    // Affichage des monstres finaux
    if (game.getIndex() == 9 && !(game.getBossDefeated(bossFinal))){
        window.print(monsterFinal1.getX(), monsterFinal1.getY() + 1, 'B');
        if (game.getFinalPhase() > 1){
            window.print(monsterFinal2.getX(), monsterFinal2.getY() + 1, 'B');
        }
        if (game.getFinalPhase() > 2){
            window.print(monsterFinal3.getX(), monsterFinal3.getY() + 1, 'B');
        }
    }

    // Affichage de la fenêtre
    window.draw();
}

void txtLoop(Game &game)
{
    // Création de la fenêtre
    WinTXT window(game.getActive().getDimX(), game.getActive().getDimY()+1);

    // Récupération de l'input
    int input;

    do
    {
        const Map &map = game.getActive();

        // Affichage de la fenêtre
        txtDisplay(window, game, map);

        // Attente de 10ms en format windows32
#ifdef _WIN32
        Sleep(10);
#else   
        // Attente de 10ms en format linux
        usleep(100000);
#endif

        // Actions automatiques
        game.automaticActions();

        // Récupération de l'input
        input = window.getCh();
    
        // Switch sur l'input
        switch (input)
        {
        case 'q':
            game.keyboardAction('q');
            break;
        case 'd':
            game.keyboardAction('d');
            break;
        case 'z':
            game.keyboardAction('z');
            break;
        case 's':
            game.keyboardAction('s');
            break;
        case 'x':
            game.keyboardAction('x');
            break;
        case 'r':
            game.keyboardAction('r');
            break;
        }

        // Tant que le joueur n'a pas quitté
    } while (game.getQuit() == false); 
}

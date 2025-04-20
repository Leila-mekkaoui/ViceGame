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
    const Player &player = game.getConstPly();
    const Mob &knight = game.getConstKnight();
    const Mob &skeleton = game.getConstSkeleton();
    const Mob &monster = game.getConstMonster();
    const Mob &guide = game.getConstGuide();
    const Mob &monsterFinal1 = game.getConstMonsterFinal1();
    const Mob &monsterFinal2 = game.getConstMonsterFinal2();
    const Mob &monsterFinal3 = game.getConstMonsterFinal3();

    window.clear();
    //Display la vie
    window.print(0, 0, (char*)"Vie : ");
    for (int i = 0; i < player.getLives(); ++i)
    {
        window.print(6 + i, 0, 'c');
    }

    for (int x = 0; x < map.getDimX(); ++x)
        for (int y = 0; y < map.getDimY(); ++y)
            window.print(x, y+1, map.getXYasChar(x, y)); //affiche la map

    window.print(player.getX(), player.getY()+1, 'P'); //player

    window.print(guide.getX(), guide.getY()+1, 'G'); //guide
    if (game.getIndex() == 4){
        window.print(knight.getX(), knight.getY() + 1, 'B');
        window.print(skeleton.getX(), skeleton.getY() + 1, 'B');
        window.print(monster.getX(), monster.getY() + 1, 'B');
    }

    if (game.getIndex() == 9 && game.getBossDefeated(game.getConstBossFinal())){
        window.print(monsterFinal1.getX(), monsterFinal1.getY() + 1, 'B');
        if (game.getFinalPhase() > 1){
            window.print(monsterFinal2.getX(), monsterFinal2.getY() + 1, 'B');
        }
        if (game.getFinalPhase() > 2){
            window.print(monsterFinal3.getX(), monsterFinal3.getY() + 1, 'B');
        }
    }

    

    window.draw();
}

void txtLoop(Game &game)
{
    WinTXT window(game.getActive().getDimX(), game.getActive().getDimY()+1);

    int input;

    do
    {
        const Map &map = game.getActive();
        
        txtDisplay(window, game, map);

#ifdef _WIN32
        Sleep(10);
#else
        usleep(100000);
#endif

        game.automaticActions();

        input = window.getCh();
    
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

    } while (game.getQuit() == false); 
}

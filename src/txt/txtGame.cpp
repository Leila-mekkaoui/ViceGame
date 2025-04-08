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
    const Mob &guide = game.getConstGuide();

    window.clear();
    //Display la vie
    window.print(0, 0, (char*)"Vie : "); // Ajout d'un cast explicite pour corriger l'avertissement
    for (int i = 0; i < player.getLives(); ++i)
    {
        window.print(6 + i, 0, 'c');
    }

    for (int x = 0; x < map.getDimX(); ++x)
        for (int y = 0; y < map.getDimY(); ++y)
            window.print(x, y+1, map.getXYasChar(x, y));

    window.print(player.getX(), player.getY()+1, 'P'); 

    window.print(guide.getX(), guide.getY()+1, 'G');
    if (game.getIndex() == 3){
        window.print(knight.getX(), knight.getY() + 1, 'B');
        window.print(skeleton.getX(), skeleton.getY() + 1, 'B');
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

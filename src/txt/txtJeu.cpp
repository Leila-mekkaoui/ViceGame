#include <iostream>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#include "winTxt.h"
#include "../core/Jeu.h"

void txtDisplay(WinTXT &window, const Jeu &game, const Map &map)
{  
    const Player &player = game.getConstPly();
    const Mob &chevalier = game.getConstChevalier();

    window.clear();
    //Display la vie
    window.print(0, 0, (char*)"Vie : "); // Ajout d'un cast explicite pour corriger l'avertissement
    for (int i = 0; i < player.getVies(); ++i)
    {
        window.print(6 + i, 0, 'c');
    }

    // Display the map
    for (int x = 0; x < map.getDimX(); ++x)
        for (int y = 0; y < map.getDimY(); ++y)
            window.print(x, y+1, map.getXYasChar(x, y));

    // Display the player
    window.print(player.getX(), player.getY()+1, 'P'); 
    window.print(chevalier.getX(), chevalier.getY() + 1, 'B'); // Correction de l'accès à boss

    window.draw();
}

void txtLoop(Jeu &game)
{
    WinTXT window(game.getActive().getDimX(), game.getActive().getDimY()+1); // Use the first map for dimensions

    int input;

    do
    {
        // Get the active map
        const Map &map = game.getActive();
        
        // Display it
        txtDisplay(window, game, map);

#ifdef _WIN32
        Sleep(10);
#else
        usleep(100000);
#endif

        game.actionsAutomatiques();

        input = window.getCh();
    
        switch (input)
        {
        case 'q':
            game.actionClavier('q');
            break;
        case 'd':
            game.actionClavier('d');
            break;
        case 'z':
            game.actionClavier('z');
            break;
        case 's':
            game.actionClavier('s');
            break;
        case 'x':
            game.actionClavier('x');  // quitte avec x
            break;
        case 'r':
            game.actionClavier('r');
            break;
        }

    } while (game.getQuit() == false); 
}

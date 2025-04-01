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

    window.clear();

    // Display the map
    for (int x = 0; x < map.getDimX(); ++x)
        for (int y = 0; y < map.getDimY(); ++y)
            window.print(x, y, map.getXYasChar(x, y));

    // Display the player
    window.print(player.getX(), player.getY(), 'P'); 

    window.draw();
}

void txtLoop(Jeu &game)
{
    WinTXT window(game.getActive().getDimX(), game.getActive().getDimY()); // Use the first map for dimensions

    int input;

    do
    {
        // Get the active map
        const Map &map = game.getActive();
        
        // Display it
        txtDisplay(window, game, map);

#ifdef _WIN32
        Sleep(100);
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
            game.keyboardAction('x');  // Stop the game with x
            break;
        case 'r':
            game.keyboardAction('r');
            break;
        }

    } while (game.getQuit() == false); 
}

#include <iostream>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif
#include "winTxt.h"
#include "../core/Jeu.h"

void txtAff(WinTXT &win, const Jeu &jeu)
{
    const Map &map = jeu.getConstMap();
    int playerX = jeu.getPlayerX();
    int playerY = jeu.getPlayerY();

    win.clear();

    // Affichage de la carte
    for (int x = 0; x < map.getDimX(); ++x)
    {
        for (int y = 0; y < map.getDimY(); ++y)
        {
            win.print(x, y, map.getXY(x, y));  // Affiche chaque case de la carte
        }
    }

    // Affichage du joueur
    win.print(playerX, playerY, 'P');  // Affiche le joueur à sa position

    win.draw();
}

void txtBoucle(Jeu &jeu)
{
    WinTXT win(jeu.getConstMap().getDimX(), jeu.getConstMap().getDimY());

    bool ok = true;
    int c;

    do
    {
        txtAff(win, jeu);

#ifdef _WIN32
        Sleep(100);
#else
        usleep(100000);
#endif

        jeu.actionsAutomatiques();

        c = win.getCh();  // Lire un caractère
        switch (c)
        {
        case 'g':
            jeu.actionClavier('g');
            break;
        case 'd':
            jeu.actionClavier('d');
            break;
        case 'h':
            jeu.actionClavier('h');
            break;
        case 'b':
            jeu.actionClavier('b');
            break;
        case 'q':
            ok = false;
            break;
        }

    } while (ok);
}



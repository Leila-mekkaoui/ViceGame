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
    const Player &ply = jeu.getConstPly();

    win.clear();

    // Affichage de la carte
    for (int x = 0; x < map.getDimX(); ++x)
		for (int y = 0; y < map.getDimY(); ++y)
			win.print(x, y, map.getXYasChar(x, y));

    // Affichage du joueur
    win.print(ply.getX(),ply.getY(), 'P'); 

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
        case 'q':
            jeu.actionClavier('q');
            break;
        case 'd':
            jeu.actionClavier('d');
            break;
        case 'z':
            jeu.actionClavier('z');
            break;
        case 's':
            jeu.actionClavier('s');
            break;
        case 'x':
            ok = false;
            break;
        }

    } while (ok);
}



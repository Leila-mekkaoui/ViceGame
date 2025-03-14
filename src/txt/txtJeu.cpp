#include <iostream>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#include "winTxt.h"
#include "../core/Jeu.h"

void txtAff(WinTXT &win, const Jeu &jeu, const Map &map)
{  
    const Player &ply = jeu.getConstPly();

    win.clear();

    //affiche la carte 

    for (int x = 0; x < map.getDimX(); ++x)
        for (int y = 0; y < map.getDimY(); ++y)
            win.print(x, y, map.getXYasChar(x, y));

    // affiche le joueur
    win.print(ply.getX(), ply.getY(), 'P'); 

    win.draw();
}

void txtBoucle(Jeu &jeu)
{
    const Player &ply = jeu.getConstPly();
    WinTXT win(jeu.getConstMap1().getDimX(), jeu.getConstMap1().getDimY()); // Utilise la première carte pour les dimensions

    bool ok = true;
    int c;

    do
    {
        // récupère la carte active
        const Map &map = jeu.getActive();
        
        // et on l'affiche
        txtAff(win, jeu, map);

#ifdef _WIN32
        Sleep(100);
#else
        usleep(100000);
#endif

        jeu.actionsAutomatiques();  // y'en a pas pour l'instant mais je le laisse au cas où

        c = win.getCh();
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
            ok = false;  // arrête le jeu à x
            break;
        }

        // regarde si le joueur a pris une porte 
        if (jeu.getConstMap1().isOnDoor(ply.getX(), ply.getY(), jeu.getActive()) || 
            jeu.getConstMap2().isOnDoor(ply.getX(), ply.getY(), jeu.getActive()))
        {
            jeu.getPly().teleportToOppositeDoor(jeu.getActive());  // tp aux bonnes coordonnées
            jeu.switchMap();  // change la carte
        }

    } while (ok); 
}

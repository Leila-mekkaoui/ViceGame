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

    // Affichage de la carte
    for (int x = 0; x < map.getDimX(); ++x)
        for (int y = 0; y < map.getDimY(); ++y)
            win.print(x, y, map.getXYasChar(x, y));

    // Affichage du joueur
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
        // Obtenir la carte active
        const Map &map = jeu.getActive();
        
        // Afficher la carte active
        txtAff(win, jeu, map);  // Afficher la carte active (mapChoice)

#ifdef _WIN32
        Sleep(100);
#else
        usleep(100000);
#endif

        jeu.actionsAutomatiques();  // Gérer les actions automatiques si nécessaire

        c = win.getCh();  // Lire un caractère depuis l'entrée utilisateur
        switch (c)
        {
        case 'q':
            jeu.actionClavier('q');
            break;
        case 'd':
            jeu.actionClavier('d');  // Déplacer à droite
            break;
        case 'z':
            jeu.actionClavier('z');  // Déplacer en haut
            break;
        case 's':
            jeu.actionClavier('s');  // Déplacer en bas
            break;
        case 'x':
            ok = false;  // Quitter le jeu si 'x' est pressé
            break;
        }

        // Vérifier si le joueur a traversé une porte et changer de carte si nécessaire
        if (jeu.getConstMap1().isOnDoor(ply.getX(), ply.getY(), jeu.getActive()) || 
            jeu.getConstMap2().isOnDoor(ply.getX(), ply.getY(), jeu.getActive()))  // Vérifier sur les deux cartes
        {
            jeu.getPly().teleportToOppositeDoor(jeu.getActive());  // Téléportation vers l'autre carte
            jeu.switchMap();  // Changer de carte
        }

        // Affichage de la carte après le changement, si nécessaire
        txtAff(win, jeu, jeu.getActive());  // Redessiner avec la nouvelle carte active

    } while (ok); 
}

#ifndef _JEU_H
#define _JEU_H

#include "Map.h"  // On garde la dépendance à Map pour la gestion de la carte.

class Jeu
{
private:
    Map map;      // La carte
    int playerX;  // Position du joueur
    int playerY;  // Position du joueur

public:
    Jeu();

    void movePlayer(char direction);   // Déplacer le joueur
    void actionsAutomatiques();        // Gérer les actions automatiques (si nécessaire)
    bool actionClavier(const char touche);  // Action au clavier

    const Map &getConstMap() const;  // Accesseur pour la carte
    int getPlayerX() const;          // Position X du joueur
    int getPlayerY() const;          // Position Y du joueur
};

#endif






#include "Jeu.h"

Jeu::Jeu() : map(), playerX(0), playerY(0) {}

bool Jeu::actionClavier(const char touche)
{
    switch (touche)
    {
    case 'g':  // Déplacer à gauche
        if (map.getXY(playerX - 1, playerY) != '#') playerX--;
        break;
    case 'd':  // Déplacer à droite
        if (map.getXY(playerX + 1, playerY) != '#') playerX++;
        break;
    case 'h':  // Déplacer en haut
        if (map.getXY(playerX, playerY - 1) != '#') playerY--;
        break;
    case 'b':  // Déplacer en bas
        if (map.getXY(playerX, playerY + 1) != '#') playerY++;
        break;
    }
    return true;
}

void Jeu::actionsAutomatiques()
{
    // Aucune action automatique pour l'instant, laisse vide ou implémente selon besoin
}

const Map &Jeu::getConstMap() const { return map; }

int Jeu::getPlayerX() const { return playerX; }

int Jeu::getPlayerY() const { return playerY; }





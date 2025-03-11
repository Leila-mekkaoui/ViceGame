#include "Jeu.h"

Jeu::Jeu() : ter(), player() {}

// Action clavier qui déplace le joueur
bool Jeu::actionClavier(const char touche)
{
    switch (touche)
    {
    case 'g': // gauche
        player.moveLeft(ter);
        break;
    case 'd': // droite
        player.moveRight(ter);
        break;
    case 'h': // haut
        player.moveUp(ter);
        break;
    case 'b': // bas
        player.moveDown(ter);
        break;
    }
    return false;
}



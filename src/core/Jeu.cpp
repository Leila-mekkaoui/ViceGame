#include "Jeu.h"

Jeu::Jeu() : map(), player()
{
    // Initialisation de la carte et du joueur
}

bool Jeu::isRunning() const {
    return true;  // Pour l'instant, nous faisons tourner le jeu en boucle
}

void Jeu::handleKeyboardAction(const char touche)
{
    switch (touche)
    {
    case 'g':  // Gauche
        player.moveLeft(map);
        break;
    case 'd':  // Droite
        player.moveRight(map);
        break;
    case 'h':  // Haut
        player.moveUp(map);
        break;
    case 'b':  // Bas
        player.moveDown(map);
        break;
    default:
        break;
    }
}

void Jeu::update()
{
    // Peut être étendu plus tard pour ajouter des ennemis ou autres actions
}

#include "Jeu.h"

Jeu::Jeu() : map(), ply() {}

bool Jeu::actionClavier(const char touche)
{
    switch (touche)
    {
    case 'q':  // Déplacer à gauche
        ply.gauche(map);
        break;
    case 'd':  // Déplacer à droite
        ply.droite(map);
        break;
    case 'z':  // Déplacer en haut
        ply.haut(map);
        break;
    case 's':  // Déplacer en bas
        ply.bas(map);
        break;
    }
    return true;
}

void Jeu::actionsAutomatiques()
{
    // Aucune action automatique pour l'instant, laisse vide ou implémente selon besoin
}





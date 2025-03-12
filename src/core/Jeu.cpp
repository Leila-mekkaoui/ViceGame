#include "Jeu.h"

Jeu::Jeu() : map1(1), map2(2), ply(), mapActive(false) {}

bool Jeu::actionClavier(const char touche)
{
    Map& activeMap = mapActive ? map2 : map1;  // Sélectionne la carte active

    switch (touche)
    {
    case 'q':  // Déplacer à gauche
        ply.gauche(activeMap);
        break;
    case 'd':  // Déplacer à droite
        ply.droite(activeMap);
        break;
    case 'z':  // Déplacer en haut
        ply.haut(activeMap);
        break;
    case 's':  // Déplacer en bas
        ply.bas(activeMap);
        break;
    case 'm':  // Basculer entre les cartes (par exemple avec la touche 'm')
        switchMap();
        break;
    }
    return true;
}


void Jeu::actionsAutomatiques()
{
    // Aucune action automatique pour l'instant, laisse vide ou implémente selon besoin
}

void Jeu::switchMap()
{
    mapActive = !mapActive;  // Bascule entre les deux cartes
}

Player &Jeu::getPly() {
    return ply;  // Renvoie une référence non-const à l'objet Player
}

const Map &Jeu::getActive() const
{
    return mapActive ? map2 : map1;  // Retourne map2 si mapActive est true, sinon map1
}
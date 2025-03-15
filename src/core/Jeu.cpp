#include "Jeu.h"

Jeu::Jeu() : map1(1), map2(2), ply(), mapActive(false) {}

bool Jeu::actionClavier(const char touche)
{
    Map& activeMap = mapActive ? map2 : map1;  // pour selectionner la carte active

    switch (touche) // zqsd pour se déplacer
    {
    case 'q': 
        ply.gauche(activeMap);
        break;
    case 'd':
        ply.droite(activeMap);
        break;
    case 'z':
        ply.haut(activeMap);
        break;
    case 's':
        ply.bas(activeMap);
        break;
    case 'm':  // changer de carte mais ça marche pas je crois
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
    mapActive = !mapActive; 
}

Player &Jeu::getPly() {
    return ply; 
}

const Map &Jeu::getActive() const
{
    return mapActive ? map2 : map1;
}
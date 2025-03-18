#include "Jeu.h"

Jeu::Jeu() : ply(), mapIndex(0) {
    for (int i = 1; i <= 5; ++i) { //stocker comme un tableau, 0 est map(1)
        maps.emplace_back(i);
    }
}

bool Jeu::actionClavier(const char touche)
{
    Map& activeMap = maps[mapIndex];  // Récupérer la carte active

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
    case 'm':  // Changer de carte
        switchMap();
        break;
    }
    return true;
}

void Jeu::actionsAutomatiques()
{
    // Aucune action automatique pour l'instant
}

void Jeu::switchMap()
{
    if (mapIndex < static_cast<int>(maps.size()) - 1) {  
        mapIndex++;
    }
}


Player& Jeu::getPly() {
    return ply; 
}

const Map& Jeu::getActive() const
{
    return maps[mapIndex];
}

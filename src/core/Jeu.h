#ifndef _JEU_H
#define _JEU_H

#include "Map.h"  // On garde la dépendance à Map pour la gestion de la carte.
#include "Player.h"

class Jeu
{
private:
    Map map;      // La carte
    Player ply;

public:
    Jeu();

    void actionsAutomatiques();        // Gérer les actions automatiques (si nécessaire)
    bool actionClavier(const char touche);  // Action au clavier

    const Map &getConstMap() const;  // Accesseur pour la carte
    const Player &getConstPly() const;
};

inline const Map &Jeu::getConstMap() const {return map;}

inline const Player &Jeu::getConstPly() const {return ply;}

#endif






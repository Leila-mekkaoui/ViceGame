#ifndef _JEU_H
#define _JEU_H

#include "Map.h"  // On garde la dépendance à Map pour la gestion de la carte.
#include "Player.h"
#include <vector>

class Jeu
{
private:

    Player ply;
    std::vector<Map> maps;  // Liste des maps
    int mapIndex;           // Index de la map active


public:
    Jeu();
    bool quit = false;

    void actionsAutomatiques();        // Gérer les actions automatiques (si nécessaire)
    bool actionClavier(const char touche);  // Action au clavier

    //const Map &getConstMap1() const;  // Accesseur pour la première carte
    //const Map &getConstMap2() const;  // Accesseur pour la deuxième carte
    const Player &getConstPly() const;

    void switchMap();  
    const Map &getActive() const;
    Player &getPly();
    
    void static testRegression ();
};

//inline const Map &Jeu::getConstMap1() const {return map1;}
//inline const Map &Jeu::getConstMap2() const {return map2;}
inline const Player &Jeu::getConstPly() const {return ply;}

#endif






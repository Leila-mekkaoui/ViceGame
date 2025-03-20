#ifndef _JEU_H
#define _JEU_H

#include "Map.h"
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

    void actionsAutomatiques();
    bool actionClavier(const char touche);

    const Player &getConstPly() const;

    void switchMap();  
    const Map &getActive() const;
    Player &getPly();
    
    void static testRegressionJeu ();
};

inline const Player &Jeu::getConstPly() const {return ply;}

#endif






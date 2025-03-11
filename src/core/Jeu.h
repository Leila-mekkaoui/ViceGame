#ifndef _JEU_H
#define _JEU_H

#include "Map.h"
#include "Player.h"

/**
@brief Un jeu = un terrain et un joueur
*/
class Jeu
{
private:
    Map map;    // Carte du jeu
    Player player; // Joueur

public:
    Jeu();  // Constructeur

    const Map &getConstMap() const;   //< Accesseur pour l'affichage
    const Player &getConstPlayer() const; //< Accesseur pour l'affichage

    void handleKeyboardAction(const char touche);  //< Actions du joueur
    void update();  //< Met à jour le jeu

    bool isRunning() const;  //< Vérifie si le jeu doit continuer
};

inline const Map &Jeu::getConstMap() const { return map; }
inline const Player &Jeu::getConstPlayer() const { return player; }

#endif

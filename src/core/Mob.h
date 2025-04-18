// Mob.h
#ifndef _MOB_H
#define _MOB_H

#include "Map.h"
#include "Player.h"
#include <stdlib.h>

/**
@brief Un Mob = sa position 2D et sa direction
*/
class Mob
{

private:
    int m_x;
    int m_y;
    int m_dir;
    int m_moveCounter;
    bool isThere = false;
    static const int MOVE_DELAY = 3;

public:
    /**
     * @brief Constructeur par défaut de Mob
     */
    Mob();

    /**
     * @brief Constructeur de Mob avec position initiale
     * @param x Position initiale en X
     * @param y Position initiale en Y
     */
    Mob(int x, int y); 
    
    /**
     * @brief Récupère la position X du Mob
     * @return La position X
     */
    int getX() const;

    /**
     * @brief Récupère la position Y du Mob
     * @return La position Y
     */
    int getY() const;

    /**
     * @brief Définit la position X du Mob
     * @param x Nouvelle position X
     */
    void setX(int x);

    /**
     * @brief Définit la position Y du Mob
     * @param y Nouvelle position Y
     */
    void setY(int y);

    /**
     * @brief Déplace le Mob vers le joueur
     * @param map Référence à la carte actuelle
     * @param player Référence au joueur
     */
    void moveToPlayer(const Map &map, const Player &player, const Mob &m1, const Mob &m2);

    /**
     * @brief Déplace le Mob vers une position spécifique
     * @param map Référence à la carte actuelle
     * @param x Position cible en X
     * @param y Position cible en Y
     */
    void moveToPosition(const Map &map, int x, int y);

    /**
     * @brief Déplace automatiquement le Mob
     * @param map Référence à la carte actuelle
     */
    void moveAuto(const Map &map);

    /**
     * @brief Définit si le Mob est présent
     * @param val true si le Mob est présent, false sinon
     */
    void setIsThere(bool val);

    /**
     * @brief Vérifie si le Mob est présent
     * @return true si le Mob est présent, false sinon
     */
    bool getIsThere() const;

    /**
     * @brief Effectue un test de régression sur la classe Mob
     */
    void static testRegressionMob();
};

#endif
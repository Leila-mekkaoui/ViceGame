#ifndef _MOB_H
#define _MOB_H

#include "Map.h"
#include "Player.h"
#include <stdlib.h>

/**
 * @class Mob
 * @brief Class pour gérer les mobs
 */
class Mob
{
private:
    int m_x; /** @brief position x du mob*/
    int m_y; /** @brief position y du mob*/
    int m_dir; /** @brief direction du mob pour le deplacement automatique*/
    int m_moveCounter; /** @brief compteur de déplacement*/
    bool isThere = false; /** @brief indique si le mob est présent*/
    static const int MOVE_DELAY = 3; /** @brief délai de déplacement*/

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
     * @param m1 Référence au premier autre mob présent sur la carte
     * @param m2 Référence au deuxième autre mob présent sur la carte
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
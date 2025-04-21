/**
@brief Module gérant un Boss
@file BossIA.h
@date 2025/04/02
*/

#ifndef _BOSS_H
#define _BOSS_H

#include "Map.h"
#include "Player.h"
#include <stdlib.h>

/**
 * @class Boss
 * @brief Class pour gérer le Boss
 */
class Boss
{

private:
    int life; /**< @brief Vie actuelle du Boss */
    int maxLife; /**< @brief Vie maximale du Boss */
    bool defeated; /**< @brief Statut indiquant si le Boss est vaincu */

public:
    /**
     * @brief Constructeur par défaut du Boss
     */
    Boss();

    /**
     * @brief Constructeur avec initialisation de la vie
     * @param L Vie initiale du Boss
     */
    Boss(int L);

    /**
     * @brief Définit la vie actuelle du Boss
     * @param L Nouvelle valeur de la vie
     */
    void setLife(int L);

    /**
     * @brief Récupère la vie actuelle du Boss
     * @return La vie actuelle
     */
    int getLife() const;

    /**
     * @brief Récupère la vie maximale du Boss
     * @return La vie maximale
     */
    int getMaxLife() const;

    /**
     * @brief Vérifie si le Boss est vaincu
     * @return true si le Boss est vaincu, false sinon
     */
    bool isDefeated() const;

    /**
     * @brief Définit le statut de défaite du Boss
     * @param d Statut de défaite (true ou false)
     */
    void setDefeated(bool d);

    /**
     * @brief Effectue un test de régression sur la classe Boss
     */
    void static testRegressionBoss();

};

#endif

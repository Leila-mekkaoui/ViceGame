#ifndef _JEU_H
#define _JEU_H

#include "Map.h"
#include "Player.h"
#include <vector>

/** 
 * @class Jeu
 * @brief Classe qui gère le jeu avec le joueur et les cartes.
 */

class Jeu
{
private:

    Player ply;
    std::vector<Map> maps;  // Liste des maps
    int mapIndex;           // Index de la map active
    bool quit = false;

public:
    /**
    * @brief Constructeur du Jeu
    * Crée un jeu
    */
    Jeu();

    /**
     * @brief Permet de changer à la variable quit
     * @param q Nouvelle valeur de quit
     */
    void setQuit(bool q);

     /**
     * @brief Permet d'accéder à la variable quit
     */
    bool getQuit()const;
    
    /**
     * @brief Fonction qui vérifie toutes les actions automatisé du jeu
     */
    void actionsAutomatiques();

    /**
     * @brief Procédure qui associe les entrées claviers avec leur actions
     */
    bool actionClavier(const char touche);

    /**
     * @brief Fonction pour accéder à une référence de joueur non modifié
     */
    const Player &getConstPly() const;

    /**
     * @brief Procédure pour changer la map active
     */
    void switchMap();  

    /**
     * @brief Fonction pour accéder à une référence non modifié de la map active
     */
    const Map &getActive() const;

    /**
     * @brief Fonction pour accéder une référence de joueur
     * @return Référence de Joueur
     */
    Player &getPly();
    
    /**
     * @brief Test de regression pour tester au fur et à mesure les nouvelles fonctions
     */
    void static testRegressionJeu ();
};

inline const Player &Jeu::getConstPly() const {return ply;}

#endif






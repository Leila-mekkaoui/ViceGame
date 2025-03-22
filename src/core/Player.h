#ifndef PLAYER_H
#define PLAYER_H
#include "Map.h"

/** 
 * @class Player
 * @brief Classe représentant le joueur et ses actions sur la carte.
 */
class Player {
    private:
    int x, y; //coordonnées x et y du joueur
    bool isDead = false; // info si le joueur est mort

    public:
    /**
     * @brief Constructeur de la classe Player.
     * Initialise le joueur avec la position par défaut (1, 9).
     */
    Player();



    /**
     * @brief Déplace le joueur vers la gauche si possible.
     * @param m Référence constante à la carte actuelle.
     */
    void gauche(const Map &m);

    /**
     * @brief Déplace le joueur vers la droite si possible.
     * @param m Référence constante à la carte actuelle.
     */
    void droite(const Map &m);

    /**
     * @brief Déplace le joueur vers le haut si possible.
     * @param m Référence constante à la carte actuelle.
     */
    void haut(const Map &m);

    /**
     * @brief Déplace le joueur vers le bas si possible.
     * @param m Référence constante à la carte actuelle.
     */
    void bas(const Map &m);



    /**
     * @brief Obtient la coordonnée x du joueur.
     * @return Position x actuelle du joueur (entier).
     */
    int getX() const;

    /**
     * @brief Obtient la coordonnée y du joueur.
     * @return Position y actuelle du joueur. (entier)
     */
    int getY() const;
    
    /**
     * @brief Téléporte le joueur vers la porte suivante de la carte.
     * @param m Référence constante à la carte actuelle.
     */
    void teleportToOppositeDoor(const Map &m); 

    /**
     * @brief Teste les fonctionnalités de la classe Player.
     */
    void static testRegressionPlayer();


};

inline int Player::getX() const {return x;}

inline int Player::getY() const {return y;}


#endif
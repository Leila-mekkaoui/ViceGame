#ifndef PLAYER_H
#define PLAYER_H
#include "Map.h"

/** 
 * @class Player
 * @brief Classe représentant le joueur et ses actions sur la carte.
 */
class Player {
    private:
    int x, y; /** @brief position du joueur*/
    bool isDead = false; /** @brief indique si le joueur est mort*/
    int lives = 3; /** @brief nombre de vies du joueur*/

    public:
    /**
     * @brief Constructeur de la classe Player.
     * Initialise le joueur avec la position par défaut (1, 9).
     */
    Player();

    /**
     * @brief Réinitialise le joueur.
     */
    void reset();

    /**
     * @brief Déplace le joueur vers la gauche si possible.
     * @param m Référence constante à la carte actuelle.
     */
    void left(const Map &m);

    /**
     * @brief Déplace le joueur vers la droite si possible.
     * @param m Référence constante à la carte actuelle.
     */
    void right(const Map &m);

    /**
     * @brief Déplace le joueur vers le haut si possible.
     * @param m Référence constante à la carte actuelle.
     */
    void up(const Map &m);

    /**
     * @brief Déplace le joueur vers le bas si possible.
     * @param m Référence constante à la carte actuelle.
     */
    void down(const Map &m);

    /**
     * @brief Définit la coordonnée x du joueur.
     * @param nx La nouvelle coordonnée x.
     */
    void setX(int nx);

    /**
     * @brief Définit la coordonnée y du joueur.
     * @param ny La nouvelle coordonnée y.
     */
    void setY(int ny);
    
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
     * @brief Vérifie si le joueur est mort.
     * @return true si le joueur est mort, false sinon.
     */
    bool isDeadPlayer() const;

    /**
     * @brief Obtient le nombre de vies restantes du joueur.
     * @return Nombre de vies restantes.
     */
    int getLives() const;


    /**
     * @brief Définit le nombre de vies du joueur.
     * @param v Le nombre de vies à définir.
     */
    void setLives(int v);

    /**
     * @brief Incrémente les vies de un
     */
    void increaseLife();

    /**
     * @brief Décremente la vie de 1
     */
    void decreaseLife();

    /**
     * @brief Définit l'état de mort du joueur.
     * @param b true si le joueur est mort, false sinon.
     */
    void setIsDead(bool b);


    /**
     * @brief Téléporte le joueur vers la porte suivante de la carte.
     * @param m Référence constante à la carte actuelle.
     */
    void teleportToOppositeDoor(); 

    /**
     * @brief Teste les fonctionnalités de la classe Player.
     */
    void static testRegressionPlayer();


};

inline int Player::getX() const {return x;}

inline int Player::getY() const {return y;}


#endif
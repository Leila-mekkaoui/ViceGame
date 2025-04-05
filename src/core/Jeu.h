#ifndef _JEU_H
#define _JEU_H

#include "Map.h"
#include "Player.h"
#include "Boss.h"
#include "Mob.h"
#include <vector>
#include <ctime>


/** 
 * @class Jeu
 * @brief Classe qui gère le jeu avec le joueur et les cartes.
 */

class Jeu
{
private:

    Player ply; // joueur actuel qui joue
    std::vector<Map> maps;  // Liste des maps
    int mapIndex;           // Index de la map active
    bool quit = false; // indique si le jeu est terminé ou non
    bool temp=false;
    time_t start;
    int objetsRecuperes = 0; // Compteur d'objets récupérés
    time_t temps_apres_avoir_perdu_une_vie = time(NULL);
    Mob chevalier = Mob(8,8); // Instance de Boss pour le niveau 3
    Mob squelette = Mob(10,12); // Instance de Boss pour le niveau 3
    Boss boss;
    bool bossCleared = false; // Indique si le boss a déjà été nettoyé
public:
    /**
     * @brief Constructeur du Jeu
     * Crée un jeu
     */
    Jeu();

    void setLifeBoss(int l);
    int getLifeBoss() const;
    void setBossDefeated();
    bool getBossDefeated() const;


    /**
     * @brief Permet de changer à la variable quit
     * @param q Nouvelle valeur de quit (true pour quitter, false pour continuer)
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
     * @brief Associe les entrées clavier aux actions du jeu.
     * @param touche La touche pressée par le joueur.
     * @return true si l'action a été traitée, false sinon.
     */
    bool actionClavier(const char touche);

    /**
     * @brief Fonction pour accéder à une référence de joueur non modifié
     * @return Référence de Player
     */
    const Player &getConstPly() const;

    /**
     * @brief Procédure pour changer la map active vers la suivante
     */
    void switchMap();  

    /**
     * @brief Fonction pour accéder à une référence non modifié de la map active
     * @return Référence de Map
     */
    Map getActive() const;

    /**
     * @brief Fonction pour accéder une référence de joueur
     * @return Référence de Player
     */
    Player &getPly();
    Boss &getBoss();
    Mob &getChevalier(); 
    Mob &getSquelette(); 
    /**
     * @brief Fonction pour accéder à une référence de Boss
     * @return Référence de Boss
     */
    const Boss &getConstBoss() const;
    const Mob &getConstChevalier() const;
    const Mob &getConstSquelette() const; 
    void reset();

    /**
     * @brief Test de regression pour tester au fur et à mesure les nouvelles fonctions
     */
    void static testRegressionJeu ();

    void resetObjetsRecuperes(); // Réinitialise le compteur d'objets récupérés

    void niveau3(time_t start); // Méthode pour suivre le niveau du boss
};

inline const Player &Jeu::getConstPly() const {return ply;}
inline const Boss &Jeu::getConstBoss() const { return boss; } // Correction de la méthode inline
inline const Mob &Jeu::getConstChevalier() const { return chevalier; } // Correction de la méthode inline
inline const Mob &Jeu::getConstSquelette() const { return squelette; } // Correction de la méthode inline

#endif






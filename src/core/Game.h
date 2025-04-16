#ifndef _JEU_H
#define _JEU_H

#include "Map.h"
#include "Player.h"
#include "Boss.h"
#include "Mob.h"
#include <vector>
#include <ctime>
#include "Dialogue.h"




/** 
 * @class Jeu
 * @brief Classe qui gère le jeu avec le joueur et les cartes.
 */

class Game
{
private:

    Player ply; // joueur actuel qui joue
    std::vector<Map> maps;  
    int mapIndex;  
    bool quit = false; // indique si le jeu est terminé ou non
    bool temp=false;
    time_t start;
    int itemsCollected = 0;
    time_t time_between_life_lose = time(NULL);
    Mob knight;
    Mob skeleton;
    Mob monster;
    Mob guide;

    bool guideExit = false;
    Boss boss;
    bool bossCleared = false; //peut etre pas utile de carrément le mettre ds le h
    int last_x_ply = 1;
    int last_y_ply = 1;
    Dialogue dialogue; // Add a Dialogue object to manage dialogues
public:
    /**
     * @brief Constructeur du Jeu
     * Crée un jeu
     */
    Game();

    void setLifeBoss(int L);
    int getLifeBoss() const;
    void setBossDefeated();
    bool getBossDefeated() const;
    int getIndex() const;

    void guideToPlayer();
    void playerLifeManagement();
    void guideVillager();
    void guideFinal();
    bool getGuideExit() const; // Accesseur pour guideExit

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
    void automaticActions();

    /**
     * @brief Associe les entrées clavier aux actions du jeu.
     * @param touche La touche pressée par le joueur.
     * @return true si l'action a été traitée, false sinon.
     */
    bool keyboardAction(const char touche);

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
    Mob &getKnight(); 
    Mob &getSkeleton();
    Mob &getMonster();
    Mob &getGuide();
    /**
     * @brief Fonction pour accéder à une référence de Boss
     * @return Référence de Boss
     */
    const Boss &getConstBoss() const;
    const Mob &getConstKnight() const;
    const Mob &getConstSkeleton() const;
    const Mob &getConstGuide() const;
    const Mob &getConstMonster() const;
    void reset();

    /**
     * @brief Test de regression pour tester au fur et à mesure les nouvelles fonctions
     */
    void static testRegressionJeu ();

    void resetItemsCollected(); // Réinitialise le compteur d'objets récupérés

    void Level3(time_t start); // Méthode pour suivre le niveau du boss
    void finalboss(time_t start); // Méthode pour suivre le niveau du boss

    Dialogue &getDialogue(); // Add a method to access the Dialogue object

    void loadDialoguesForMap(int mapIndex); // Load dialogues for the current map
};

inline const Player &Game::getConstPly() const {return ply;}
inline const Boss &Game::getConstBoss() const { return boss;}
inline const Mob &Game::getConstKnight() const { return knight; }
inline const Mob &Game::getConstSkeleton() const { return skeleton;}
inline const Mob &Game::getConstGuide() const { return guide;}
inline const Mob &Game::getConstMonster() const { return monster;}
inline int Game::getIndex() const {return mapIndex;}
inline Dialogue &Game::getDialogue() { return dialogue; }

#endif






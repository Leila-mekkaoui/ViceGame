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
    Mob monsterFinal1;
    Mob monsterFinal2;
    Mob monsterFinal3;
    Mob guide;

    bool mobPresent = false;
    bool guideExit = false;

    int final_phase = 1;
    bool final_phase_added = true;
    
    Boss boss_colere;
    Boss boss_final;
    int nb_skull_final = 1;
    bool bossColereCleared = false; //peut etre pas utile de carrément le mettre ds le h
    bool bossFinalCleared = false;
    int last_x_ply = 1;
    int last_y_ply = 1;
    Dialogue dialogue; // Add a Dialogue object to manage dialogues
    bool gameFinished = false; /**< @brief Indique si le jeu est terminé */
public:
    /**
     * @brief Constructeur du Jeu
     * Crée un jeu
     */
    Game();

    /**
     * @brief Définit la vie du Boss
     * @param L Nouvelle valeur de la vie du Boss
     */
    void setLifeBoss(Boss& boss, int L);

    /**
     * @brief Récupère la vie actuelle du Boss
     * @return La vie actuelle du Boss
     */
    int getLifeBoss(Boss& boss) const;

    /**
     * @brief Définit le statut du Boss comme vaincu
     */
    void setBossDefeated(Boss& boss);

    /**
     * @brief Vérifie si le Boss est vaincu
     * @return true si le Boss est vaincu, false sinon
     */
    bool getBossDefeated(const Boss& boss) const;

    /**
     * @brief Récupère l'indice de la carte active
     * @return L'indice de la carte active
     */
    int getIndex() const;

    /**
     * @brief Guide le guide vers le joueur
     */
    void guideToPlayer();

    /**
     * @brief Gère la vie du joueur
     */
    void playerLifeManagement();

    /**
     * @brief Guide les villageois
     */
    void guideVillage();


    /**
     * @brief Vérifie si le guide a quitté
     * @return true si le guide a quitté, false sinon
     */
    bool getGuideExit() const; // Accesseur pour guideExit

    /**
     * @brief Permet de changer à la variable quit
     * @param q Nouvelle valeur de quit (true pour quitter, false pour continuer)
     */
    void setQuit(bool q);

    /**
     * @brief Permet d'accéder à la variable quit
     * @return true si le jeu est terminé, false sinon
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

    void looseLife();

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

    /**
     * @brief Fonction pour accéder à une référence de Boss
     * @return Référence de Boss
     */
    Boss &getBoss();

    int getFinalPhase() const;

    /**
     * @brief Fonction pour accéder à une référence de Mob Knight
     * @return Référence de Mob Knight
     */
    Mob &getKnight(); 

    /**
     * @brief Fonction pour accéder à une référence de Mob Skeleton
     * @return Référence de Mob Skeleton
     */
    Mob &getSkeleton();

    /**
     * @brief Fonction pour accéder à une référence de Mob Monster
     * @return Référence de Mob Monster
     */
    Mob &getMonster();

    /**
     * @brief Fonction pour accéder à une référence de Mob Monster Final 1
     * @return Référence de Mob Monster Final 1
     */
    Mob &getMonsterFinal1();

    /**
     * @brief Fonction pour accéder à une référence de Mob Monster Final 2
     * @return Référence de Mob Monster Final 2
     */
    Mob &getMonsterFinal2();

    /**
     * @brief Fonction pour accéder à une référence de Mob Monster Final 3
     * @return Référence de Mob Monster Final 3
     */
    Mob &getMonsterFinal3();

    /**
     * @brief Fonction pour accéder à une référence de Mob Guide
     * @return Référence de Mob Guide
     */
    Mob &getGuide();

    /**
     * @brief Fonction pour accéder à une référence constante de Boss Colere
     * @return Référence constante de Boss
     */
    const Boss &getConstBossColere() const;

    /**
     * @brief Fonction pour accéder à une référence constante de Boss Final
     * @return Référence constante de Boss Final
     */
    const Boss &getConstBossFinal() const;

    /**
     * @brief Fonction pour accéder à une référence constante de Mob Knight
     * @return Référence constante de Mob Knight
     */
    const Mob &getConstKnight() const;

    /**
     * @brief Fonction pour accéder à une référence constante de Mob Skeleton
     * @return Référence constante de Mob Skeleton
     */
    const Mob &getConstSkeleton() const;

    /**
     * @brief Fonction pour accéder à une référence constante de Mob Guide
     * @return Référence constante de Mob Guide
     */
    const Mob &getConstGuide() const;

    /**
     * @brief Fonction pour accéder à une référence constante de Mob Monster
     * @return Référence constante de Mob Monster
     */
    const Mob &getConstMonster() const;

    /**
     * @brief Fonction pour accéder à une référence constante de Mob Monster Final 1
     * @return Référence constante de Mob Monster Final 1
     */
    const Mob &getConstMonsterFinal1() const;

    /**
     * @brief Fonction pour accéder à une référence constante de Mob Monster Final 2
     * @return Référence constante de Mob Monster Final 2
     */
    const Mob &getConstMonsterFinal2() const;

    /**
     * @brief Fonction pour accéder à une référence constante de Mob Monster Final 3
     * @return Référence constante de Mob Monster Final 3
     */
    const Mob &getConstMonsterFinal3() const;

    /**
     * @brief Réinitialise le jeu
     */
    void reset();

    void Level2(time_t current_time, Map& map);

    /**
     * @brief Test de regression pour tester au fur et à mesure les nouvelles fonctions
     */
    void static testRegressionJeu ();

    /**
     * @brief Réinitialise le compteur d'objets récupérés
     */
    void resetItemsCollected();

    /**
     * @brief Suit le niveau 3 du jeu
     * @param start Temps de début du niveau
     */
    void Level3(time_t start);


    /**
     * @brief Suit le niveau final avec le Boss
     * @param start Temps de début du niveau
     */
    void final(time_t start, time_t current_time, Map& map);

    /**
     * @brief Fonction pour accéder à l'objet Dialogue
     * @return Référence de Dialogue
     */
    Dialogue &getDialogue();

    /**
     * @brief Charge les dialogues pour la carte actuelle
     * @param mapIndex L'indice de la carte pour laquelle charger les dialogues
     */
    void loadDialoguesForMap(int mapIndex);

    /**
     * @brief Gagne une vie
     */
    void gainlife();

    void endGame();

    /**
     * @brief Vérifie si tous les dialogues ont été lus
     * @return true si tous les dialogues ont été lus, false sinon
     */
    bool areAllDialoguesRead() const;

    /**
     * @brief Vérifie si le jeu est terminé
     * @return true si le jeu est terminé, false sinon
     */
    void isGameFinished();

    /**
     * @brief Vérifie si le jeu est terminé
     * @return true si le jeu est terminé, false sinon
     */
    bool getGameFinished() const;
};

inline const Player &Game::getConstPly() const {return ply;}
inline const Boss &Game::getConstBossColere() const { return boss_colere;}
inline const Boss &Game::getConstBossFinal() const { return boss_final;}
inline const Mob &Game::getConstKnight() const { return knight; }
inline const Mob &Game::getConstSkeleton() const { return skeleton;}
inline const Mob &Game::getConstGuide() const { return guide;}
inline const Mob &Game::getConstMonster() const { return monster;}
inline const Mob &Game::getConstMonsterFinal1() const { return monsterFinal1;}
inline const Mob &Game::getConstMonsterFinal2() const { return monsterFinal2;}
inline const Mob &Game::getConstMonsterFinal3() const { return monsterFinal3;}
inline int Game::getFinalPhase() const { return final_phase;}
inline int Game::getIndex() const {return mapIndex;}
inline Dialogue &Game::getDialogue() { return dialogue; }

#endif






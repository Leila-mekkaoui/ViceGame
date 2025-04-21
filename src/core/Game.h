#ifndef _GAME_H
#define _GAME_H

#include "Map.h"
#include "Player.h"
#include "Boss.h"
#include "Mob.h"
#include <vector>
#include <ctime>
#include "Dialogue.h"

/** 
 * @class Game
 * @brief Classe qui gère le jeu, le joueur et les cartes.
 */
class Game
{
private:
    // jeu en général
    Player ply; /** @brief Joueur actuel qui joue */
    vector<Map> maps; /** @brief Vecteur de maps */
    Mob guide; /** @brief Guide */

    int mapIndex; /** @brief Indice de la map active */
    bool quit = false; /** @brief Indique si le jeu est terminé ou non */
    bool temp=false; /** @brief Indique si le jeu est en pause ou non */
    time_t start; /** @brief Temps de début du jeu */
    bool mobPresent = false; /** @brief Indique si un monstre est présent ou non */
    bool guideExit = false; /** @brief Indique si le guide a quitté ou non */

    int last_x_ply = 1; /** @brief Position x du joueur */ 
    int last_y_ply = 1; /** @brief Position y du joueur */
    Dialogue dialogue; /** @brief Dialogue */
    bool gameFinished = false; /** @brief Indique si le jeu est terminé */

    
    // labyrinthe
    Mob knight; /** @brief Mob Knight */
    Mob skeleton; /** @brief Mob Skeleton */
    Mob monster; /** @brief Mob Monster */
    int itemsCollected = 0; /** @brief Nombre d'objets collectés */

    // final
    Mob monsterFinal1; /** @brief Mob Monster Final 1 */
    Mob monsterFinal2; /** @brief Mob Monster Final 2 */
    Mob monsterFinal3; /** @brief Mob Monster Final 3 */

    Boss boss_final; /** @brief Boss Final */

    int final_phase = 1; /** @brief Phase finale */
    bool final_phase_added = true; /** @brief Indique si la phase finale a été ajoutée */

    int nb_skull_final = 1; /** @brief Nombre de crânes nécessaires pour blesser le boss final */
    bool bossFinalCleared = false; /** @brief Indique si le boss final a été clear */
    
    time_t time_between_life_lose = time(NULL); /** @brief Temps entre la perte de vie */
    
    //colère
    Boss boss_colere; /** @brief Boss Colère */
    bool bossColereCleared = false; /** @brief Indique si le boss colère a été clear */
    
    
public:
    // ========================== jeu en général ==========================

    /**
     * @brief Constructeur du Jeu
     * Crée un jeu
     */
    Game();

    /**
     * @brief Récupère l'indice de la carte active
     * @return L'indice de la carte active
     */
    int getIndex() const;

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
     * @brief Fonction pour accéder à une référence de joueur non modifié
     * @return Référence de Player
     */
    const Player &getConstPly() const;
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

    /**
     * @brief Réinitialise le jeu
     */
    void reset();

    /**
     * @brief Réinitialise les variables du jeu
     */
    void resetVariables();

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

    // ========================== Boss en général ==========================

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
     * @brief Fonction pour accéder à une référence constante de Boss Colere
     * @return Référence constante de Boss
     */
    const Boss &getConstBossColere() const;

    /**
     * @brief Fonction pour accéder à une référence constante de Boss Final
     * @return Référence constante de Boss Final
     */
    const Boss &getConstBossFinal() const;


    // ========================== Guide en général ==========================

    /**
     * @brief Guide le guide vers le joueur
     */
    void guideToPlayer();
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
     * @brief Fonction pour accéder à une référence de Mob Guide
     * @return Référence de Mob Guide
     */
    Mob &getGuide();
/**
     * @brief Fonction pour accéder à une référence constante de Mob Guide
     * @return Référence constante de Mob Guide
     */
    const Mob &getConstGuide() const;

    // ========================== Action automatique ==========================

    /**
     * @brief Gère la vie du joueur
     */
    void playerLifeManagement();

    /**
     * @brief Gère le niveau du jeu
     */
    void levelManagement(time_t &start, time_t &current_time, Map& map);

    /**
     * @brief Gère la porte du jeu
     */
    void doorManagement(time_t &current_time, Map& map);

    /**
     * @brief Gère les dégâts du joueur
     */
    void damagePlayer(time_t &current_time, Map& map);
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
     * @brief Procédure pour changer la map active vers la suivante
     */
    void switchMap();
/**
     * @brief Procédure qui fait perdre une vie au joueur
     */
    void looseLife();
/**
     * @brief Gagne une vie
     */
    void gainlife();

    
// ========================== Gestion des monstres ==========================
    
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
     * @brief Vérifie si le joueur a été touché par un monstre
     * @param monster Le monstre à vérifier
     * @param current_time Le temps actuel
     * @return true si le joueur a été touché, false sinon
     */
    bool checkMonsterCollision(const Mob& monster, time_t current_time);

    // ========================== Gestion des levels ==========================

    /**
     * @brief Fonction pour accéder à la phase finale
     * @return La phase finale
     */
    int getFinalPhase() const;
/**
     * @brief Fonction pour accéder au niveau 2
     * @param current_time Temps actuel
     * @param map Carte actuelle
     */
    void Level2(time_t current_time, Map& map);
/**
     * @brief Réinitialise le compteur d'objets récupérés
     */
    void resetItemsCollected();
/**
     * @brief Suit le niveau 3 du jeu
     * @param start Temps de début du niveau
     * @param map Carte actuelle
     */
    void Level3(time_t start, Map& map);

    /**
    * @brief Suit le niveau final avec le Boss
     * @param start Temps de début du niveau
     * @param current_time Temps actuel
     * @param map Carte actuelle
     */
    void final(time_t start, time_t current_time, Map& map);
    
    /**
     * @brief Fin du jeu
     */
    void endGame();
    
    // ========================== Test de regression ==========================
    
    /**
     * @brief Test de regression pour tester au fur et à mesure les nouvelles fonctions
     */
    void static testRegressionJeu ();


    };

inline int Game::getIndex() const {return mapIndex;}
inline const Player &Game::getConstPly() const {return ply;}
inline Dialogue &Game::getDialogue() { return dialogue; }

inline const Boss &Game::getConstBossColere() const { return boss_colere;}
inline const Boss &Game::getConstBossFinal() const { return boss_final;}

inline const Mob &Game::getConstGuide() const { return guide;}

inline const Mob &Game::getConstKnight() const { return knight; }
inline const Mob &Game::getConstSkeleton() const { return skeleton;}

inline const Mob &Game::getConstMonster() const { return monster;}
inline const Mob &Game::getConstMonsterFinal1() const { return monsterFinal1;}
inline const Mob &Game::getConstMonsterFinal2() const { return monsterFinal2;}
inline const Mob &Game::getConstMonsterFinal3() const { return monsterFinal3;}
inline int Game::getFinalPhase() const { return final_phase;}

#endif
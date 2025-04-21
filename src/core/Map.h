#ifndef _MAP_H
#define _MAP_H

#include <vector>
#include <string>
#include <cassert>
#include <ctime>
#include "../../assets/external/rapidjson/document.h"
#include "../../assets/external/rapidjson/istreamwrapper.h"
using namespace std;

/**
 * @class Map
 * @brief classe qui gère chaque carte.
 */
class Map
{
private:
    /**
     * @enum TypeCase
     * @brief Enumération des types de cases possibles sur la carte.
     */
    enum TypeCase
    {
        SPACE = ' ',
        WALL = '#',
        DOT = '.',
        DOOR = '|',
        WARNING = '!',
        TRAP = 'X',
        TP ='?',
        OBJET = 'o',
        SKULL = 'S',
        VILLAGER = 'V',
    };
    int m_dimx = 31; /** @brief largeur de la carte*/
    int m_dimy = 20; /** @brief hauteur de la carte*/
    
    /**
     * @brief Stockage interne de la carte sous forme de grille
     */
    vector<vector<TypeCase>> m_map;

    bool mapsInitialized = false; /** @brief indique si les maps sont initialisées*/
    
public:

    /**
     * @brief constructeur par défaut de la carte
     */
    Map();

    /**
     * @brief Constructeur de la carte avec un identifiant spécifique.
     * @param num L'identifiant de la carte.
     */
    Map(int num);

    int identifiant = 0; /** @brief identifiant de la carte*/
    int getIdentifiant() const; /** @brief retourne l'identifiant de la carte*/

    bool reverseLvl1 = true; /** @brief indique si la carte est inversée*/
    bool trapOnLvl1 = false; /** @brief indique si les pièges sont activés*/
    int selectPatternLvl1 = 0; /** @brief sélectionne le motif de la carte*/
    bool patternSelectedLvl1 = false; /** @brief indique si le motif est sélectionné*/

    void Level1(time_t start); /** @brief initialise la carte de niveau 1*/

    void Pattern1Lvl1(time_t start); /** @brief initialise le motif 1 de la carte de niveau 1*/
    void Pattern2Lvl1(time_t start); /** @brief initialise le motif 2 de la carte de niveau 1*/
    void Pattern3Lvl1(time_t start); /** @brief initialise le motif 3 de la carte de niveau 1*/
    void Pattern4Lvl1(time_t start); /** @brief initialise le motif 4 de la carte de niveau 1*/

    /**
     * @brief gère les pièges et les crânes du boss final
     * @param start temps de départ
     * @param phase phase du boss final
     */
    void finalboss_traps(time_t start, int phase);

    int tab_traps_final[5][2]; /** @brief tableau des pièges du boss final*/
    bool temp_final = true; /** @brief indique si le boss final est actif*/
    void ClearBossFinal(); /** @brief nettoie le boss final*/
    bool skullFinalAdded = false; /** @brief indique si le dommage est ajouté*/
    /**
     * @brief gère les pièges du niveau 3
     * @param start temps de départ
     */
    void setTrapLvl3(time_t start); 
    void ClearBossNiveau3(); /** @brief nettoie le boss du niveau 3*/

    /**
     * @brief affecte la valeur de skullFinalAdded
     * @param added nouvelle valeur de skullFinalAdded
     */
    void setSkullFinalAdded(bool added); 

    
    /**
     * @brief Vérifie si la position spécifiée est valide pour le personnage.
     * @param x Coordonnée x de la position.
     * @param y Coordonnée y de la position.
     * @return true si la position est valide, false sinon.
     */
    bool isPlayerPositionValid(const int x, const int y) const;

    /**
     * @brief Retourne l'élément de type TypeCase à la position (x, y).
     * @param x Coordonnée x de la position.
     * @param y Coordonnée y de la position.
     * @return L'élément à la position spécifiée.
     */
    TypeCase getXY(const int x, const int y) const;

     /**
     * @brief Retourne l'élément sous forme de caractère à la position (x, y).
     * @param x Coordonnée x de la position.
     * @param y Coordonnée y de la position.
     * @return L'élément à la position spécifiée en tant que char.
     */
    unsigned char getXYasChar(const int x, const int y) const;

     /**
     * @brief Obtient la largeur de la carte.
     * @return La largeur de la carte.
     */
    int getDimX() const;

    /**
     * @brief Obtient la hauteur de la carte.
     * @return La hauteur de la carte.
     */
    int getDimY() const;

     /**
     * @brief Vérifie si la position spécifiée est une porte.
     */
    bool isOnDoor(const int x, const int y) const;

    /**
     
    @brief Vérifie si la position spécifiée contient un objet.*/
    bool isOnObjet(const int x, const int y) const;

    /**
     * @brief Vérifie si la position spécifiée est un piège.
     */
    bool isOnTrap(const int x, const int y) const;

    /**
     * @brief Vérifie si la position spécifiée est un espace vide.
     */
    bool isOnSpace(const int x, const int y) const;

    /**
     * @brief Vérifie si la position spécifiée est un mur.
     */
    bool isOnWall(const int x, const int y) const;

    /**
     * @brief Vérifie si la position spécifiée est un point.
     */
    bool isOnDot(const int x, const int y) const;

    /**
     * @brief Vérifie si la position spécifiée est un attention.
     */
    bool isOnWarning(const int x, const int y) const;

    /**
     * @brief Vérifie si la position spécifiée est un dommage.
     */
    bool isOnSkull(const int x, const int y) const;


    /**
     * @brief Place un objet à la position spécifiée.
     * @param x Coordonnée x de la position.
     * @param y Coordonnée y de la position.
     */
    void setObjet(const int x, const int y);

    /**
     * @brief Place un attention à la position spécifiée.
     * @param x Coordonnée x de la position.
     * @param y Coordonnée y de la position.
     */
    void setWarning(const int x, const int y);

    /**
     * @brief Place un piège à la position spécifiée.
     * @param x Coordonnée x de la position.
     * @param y Coordonnée y de la position.
     */
    void setTrap(const int x, const int y);

    /**
     * @brief Place un mur à la position spécifiée.
     * @param x Coordonnée x de la position.
     * @param y Coordonnée y de la position.
     */
    void setWall(const int x, const int y);

    /**
     * @brief Place un espace vide à la position spécifiée.
     * @param x Coordonnée x de la position.
     * @param y Coordonnée y de la position.
     */
    void setSpace(const int x, const int y);
    
    /**
     * @brief Place une porte à la position spécifiée.
     * @param x Coordonnée x de la position.
     * @param y Coordonnée y de la position.
     */
    void setDoor(const int x, const int y);

    /**
     * @brief Place un point à la position spécifiée.
     * @param x Coordonnée x de la position.
     * @param y Coordonnée y de la position.
     */
    void setDot(const int x, const int y);

    /**
     * @brief Place un dommage à la position spécifiée.
     */
    void setSkull(const int x, const int y);

    /**
     * @brief Applique un motif de piège prédéfini sur la carte.
     */
    void trapPattern() ;

    /**
     * @brief Retourne le nombre de cartes.
     * @return Le nombre de cartes.
     */
    int static getNumberOfMaps();

    /**
     * @brief Test de régression pour valider le bon fonctionnement de la classe Map.
     */
    void static testRegressionMap();

    /**
     * @brief Charge une carte à partir d'un fichier JSON.
     * @param filename Le nom du fichier JSON.
     * @param mapIndex L'index de la carte à charger.
     * @return true si la carte est chargée avec succès, false sinon.
     */
    bool loadMapFromJson(const string &filename, int mapIndex);
};

inline int Map::getDimX() const {return m_dimx;}
inline int Map::getDimY() const {return m_dimy;}

inline Map::TypeCase Map::getXY(const int x, const int y) const
{
    assert(x >= 0 && x < m_dimx);
    assert(y >= 0 && y < m_dimy);
    return m_map[x][y];
}

inline unsigned char Map::getXYasChar(const int x, const int y) const
{
    assert(x >= 0 && x < m_dimx);
    assert(y >= 0 && y < m_dimy);
    return static_cast<unsigned char>(getXY(x, y));
}

#endif 
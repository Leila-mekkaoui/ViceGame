#ifndef _MAP_H
#define _MAP_H

#include <vector>
#include <string>
#include <cassert>
#include <ctime>
#include "../../assets/external/rapidjson/document.h"
#include "../../assets/external/rapidjson/istreamwrapper.h"
using namespace std;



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
        SKELET = 'S',
        VILLAGER = 'V',
    };
    int m_dimx = 31; //largeur de la carte
    int m_dimy = 20; // hauteur de la carte
    
    /**
     * @brief Stockage interne de la carte sous forme de grille
     */
    std::vector<std::vector<TypeCase>> m_map;
    bool mapsInitialized = false;
    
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

    int identifiant = 0;
    int getIdentifiant() const;

    bool reverseLvl1 = true;
    bool trapOnLvl1 = false;
    int selectPatternLvl1 = 0;
    bool patternSelectedLvl1 = false;

    void Level1(time_t start);

    void Pattern1Lvl1(time_t start);
    void Pattern2Lvl1(time_t start);
    void Pattern3Lvl1(time_t start);
    void Pattern4Lvl1(time_t start);

    void finalboss_traps(time_t start, int phase);
    int tab_traps_final[5][2];
    bool temp_final = true;
    void ClearBossFinal();
    bool skeletFinalAdded = false;
    void setTrapLvl3(time_t start);
    void ClearBossNiveau3();

    void setSkeletFinalAdded(bool added);

    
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
    bool isOnSkelet(const int x, const int y) const;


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
    void setSkelet(const int x, const int y);




    /**
     * @brief Applique un motif de piège prédéfini sur la carte.
     */
    void trapPattern() ;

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
    bool loadMapFromJson(const std::string &filename, int mapIndex);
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








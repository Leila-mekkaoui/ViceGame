#ifndef _MAP_H
#define _MAP_H

#include <vector>
#include <string>
#include <cassert>
#include <ctime>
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
        DAMAGE = 'D',
    };
    int m_dimx = 31; //largeur de la carte
    int m_dimy = 20; // hauteur de la carte
    
    /**
     * @brief Stockage interne de la carte sous forme de grille
     */
    std::vector<std::vector<TypeCase>> m_map;

    int damage_count = 0; // Compteur de dommages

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

    bool inverse_niveau1 = true;
    bool pieges_actives_niveau1 = false;
    int selection_pattern_niveau1 = 0;
    bool pattern_est_selectionne_niveau1 = false;

    void niveau1(time_t start);

    void pattern1_niveau1(time_t start);
    void pattern2_niveau1(time_t start);
    void pattern3_niveau1(time_t start);
    void pattern4_niveau1(time_t start);
    void niveau3(time_t start);
    /**
     * @brief Vérifie si la position spécifiée est valide pour le personnage.
     * @param x Coordonnée x de la position.
     * @param y Coordonnée y de la position.
     * @return true si la position est valide, false sinon.
     */
    bool estPositionPersoValide(const int x, const int y) const;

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

    int getcountdamage() const;
    void setcountdamage(); 
    
    void activer_piege(int x, int y);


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
    bool isOnDamage(const int x, const int y) const;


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
    void setDamage(const int x, const int y);




    /**
     * @brief Applique un motif de piège prédéfini sur la carte.
     */
    void trapPattern() ;

    /**
     * @brief Test de régression pour valider le bon fonctionnement de la classe Map.
     */
    void static testRegressionMap();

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






#ifndef _MAP_H
#define _MAP_H

#include <vector>
#include <string>
#include <cassert>
#include <time.h>

class Map
{
private:
    enum TypeCase
    {
        SPACE = ' ',
        WALL = '#',
        DOT = '.',
        DOOR = '|',
        TRAP1 = '!',
        TRAP2 = 'X',
    };
    int m_dimx;
    int m_dimy;
    
    std::vector<std::vector<TypeCase>> m_map;

public:
    Map();
    Map(int num);
    int identifiant = 0;
    bool estPositionPersoValide(const int x, const int y) const;

    TypeCase getXY(const int x, const int y) const;  // Retourner l'élément à la position (x, y)
    unsigned char getXYasChar(const int x, const int y) const;
    //void load(const std::string &mapName);  // Charger une carte depuis un fichier
    int getDimX() const; /*{  return grid.empty() ? 0 : grid[0].size(); }*/  // Largeur de la carte
    int getDimY() const; /*{return grid.size();} */ // Hauteur de la carte

    bool isOnDoor(const int x, const int y, const Map &m) const;
    bool isOnTrap(const int x, const int y, const Map &m) const;

    void trapPattern(const Map &m) ;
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







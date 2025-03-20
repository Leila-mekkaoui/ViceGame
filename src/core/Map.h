#ifndef _MAP_H
#define _MAP_H

#include <vector>
#include <string>
#include <cassert>
#include <time.h>
using namespace std;

class Map
{
private:
    enum TypeCase
    {
        SPACE = ' ',
        WALL = '#',
        DOT = '.',
        DOOR = '|',
        WARNING = '!',
        TRAP = 'X',
    };
    int m_dimx = 31;
    int m_dimy = 20;
    
    std::vector<std::vector<TypeCase>> m_map;

public:
    Map();
    Map(int num);
    int identifiant = 0;
    bool estPositionPersoValide(const int x, const int y) const;

    TypeCase getXY(const int x, const int y) const;  // Retourner l'élément à la position (x, y)
    unsigned char getXYasChar(const int x, const int y) const;
    int getDimX() const; // Largeur de la carte
    int getDimY() const; // Hauteur de la carte

    bool isOnDoor(const int x, const int y) const;
    bool isOnTrap(const int x, const int y) const;
    bool isOnSpace(const int x, const int y) const;
    bool isOnWall(const int x, const int y) const;
    bool isOnDot(const int x, const int y) const;
    bool isOnWarning(const int x, const int y) const;

    void setWarning(const int x, const int y);
    void setTrap(const int x, const int y);
    void setWall(const int x, const int y);
    void setSpace(const int x, const int y);
    void setDoor(const int x, const int y);
    void setDot(const int x, const int y);

    void trapPattern(const Map &m) ;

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






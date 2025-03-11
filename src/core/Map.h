#ifndef _MAP_H
#define _MAP_H

#include <vector>

class Map
{
private:
    std::vector<std::vector<char>> grid;  // Carte représentée par un tableau 2D

public:
    Map();  // Initialisation de la carte

    bool isWalkable(int x, int y) const;  // Vérifie si la case est traversable
    void print() const;  // Affiche la carte sur le terminal
};

#endif

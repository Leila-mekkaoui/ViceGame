#ifndef _MAP_H
#define _MAP_H

#include <vector>
#include <string>

class Map
{
private:
    std::vector<std::string> grid;  // La carte sous forme de tableau 2D de caractères

public:
    Map();

    char getXY(int x, int y) const;  // Retourner l'élément à la position (x, y)
    void load(const std::string &mapName);  // Charger une carte depuis un fichier
    int getDimX() const { return grid.empty() ? 0 : grid[0].size(); }  // Largeur de la carte
    int getDimY() const { return grid.size(); }  // Hauteur de la carte
};

#endif







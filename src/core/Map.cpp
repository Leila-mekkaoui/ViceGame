#include "Map.h"
#include <fstream>
#include <iostream>

Map::Map() {}

void Map::load(const std::string &mapName)
{
    std::ifstream file(mapName);
    if (!file.is_open())
    {
        std::cerr << "Erreur lors de l'ouverture du fichier de carte !" << std::endl;
        return;
    }

    std::string line;
    while (std::getline(file, line))
    {
        grid.push_back(line);
    }
}

char Map::getXY(int x, int y) const
{
    if (y >= 0 && y < static_cast<int>(grid.size())  && x >= 0 && x < static_cast<int>(grid[y].size()))
    {
        return grid[y][x];
    }
    return '#';  // Si on sort des limites de la carte, considérer un mur
}





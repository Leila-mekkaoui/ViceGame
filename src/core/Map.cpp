#include "Map.h"
#include <iostream>

Map::Map() {
    // Initialisation d'une carte simple avec des espaces libres et des murs
    grid = {
        {'#', '#', '#', '#', '#', '#', '#'},
        {'#', ' ', ' ', ' ', ' ', ' ', '#'},
        {'#', ' ', '#', '#', '#', ' ', '#'},
        {'#', ' ', '#', ' ', '#', ' ', '#'},
        {'#', ' ', '#', '#', '#', ' ', '#'},
        {'#', ' ', ' ', ' ', ' ', ' ', '#'},
        {'#', '#', '#', '#', '#', '#', '#'}
    };
}

bool Map::isWalkable(int x, int y) const {
    if (x < 0 || y < 0 || x >= grid.size() || y >= grid[0].size())
        return false;  // Hors des limites de la carte
    return grid[y][x] == ' ';  // Case vide, traversable
}

void Map::print() const {
    for (const auto& row : grid) {
        for (char cell : row) {
            std::cout << cell;
        }
        std::cout << std::endl;
    }
}

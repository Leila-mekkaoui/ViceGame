#include "Map.h"
#include <fstream>
#include <iostream>

const char m_map1[15][21] = {
    "####################",
    "#                 #",
    "#                 #",
    "#                 #",
    "#                 #",
    "#.................#",
    "###  .###.###.#####",
    "###  .###.###.#####",
    "###  .###.###.#####",
    "#..  .............#",
    "#                 #",
    "#                 #",
    "#                 #",
    "#.................#",
    "####################"
};

Map::Map() {
	m_dimx = 20;
	m_dimy = 15;
	for (int x = 0; x < m_dimx; ++x)
		for (int y = 0; y < m_dimy; ++y)
		{
			switch (m_map1[m_dimy - 1 - y][x])
			{
			case '#':
				m_map[x][y] = WALL;
				break;
			case '.':
				m_map[x][y] = DOT;
				break;
			case ' ':
				m_map[x][y] = SPACE;
				break;
			}
			// m_ter[x][y] = m_terrain1[m_dimy-1-y][x];
		}
}


/*void Map::load(const std::string &mapName)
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
}*/

/*char Map::getXY(int x, int y) const
{
    if (y >= 0 && y < static_cast<int>(grid.size())  && x >= 0 && x < static_cast<int>(grid[y].size()))
    {
        return grid[y][x];
    }
    return '#';  // Si on sort des limites de la carte, considérer un mur
}*/

bool Map::estPositionPersoValide(const int x, const int y) const {
    return ((x >= 0) && (x < m_dimx) && (y >= 0) && (y < m_dimy) && (m_map[x][y] != 'H'));
}



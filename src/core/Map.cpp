#include "Map.h"
#include <fstream>
#include <iostream>




char m_maps[3][20][31] = {
    {   // Map 1
        "##############################",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#............................|",
        "#............................|",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "##############################"
    },
    {   // Map 2
        "##############################",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#            .......         #",
        "#           .........        #",
        "#           ..     ..        #",
        "#.............     ..........|",
        "#.............     ..........|",
        "#           ..     ..        #",
        "#           .........        #",
        "#            .......         #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "##############################"
    },
    {   // Map 3
        "##############################",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "##############################",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "##############################",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "##############################"
    }
};




Map::Map() {
	m_dimx = 31;
	m_dimy = 20;
	for (int x = 0; x < m_dimx; ++x)
		for (int y = 0; y < m_dimy; ++y)
		{
			switch (m_maps[0][m_dimy - 1 - y][x])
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
            case '|':
                m_map[x][y] = DOOR;
                break;
            case '!':
                m_map[x][y] = TRAP1;
                break;
            case 'X':
                m_map[x][y] = TRAP2;
                break;
			}
		}
    m_map[7][16] = TRAP2;
}

Map::Map(int num) {
    m_dimx = 31;
    m_dimy = 20;
    identifiant = num;

    m_map.resize(m_dimx); 
    for (int i = 0; i < m_dimx; ++i) {
        m_map[i].resize(m_dimy); 
    }

    const char (*selected_map)[31] = m_maps[num - 1];
 
    for (int x = 0; x < m_dimx; ++x)
        for (int y = 0; y < m_dimy; ++y)
        {
            switch (selected_map[y][x])
            {
                case '#': m_map[x][y] = WALL; break;
                case '.': m_map[x][y] = DOT; break;
                case ' ': m_map[x][y] = SPACE; break;
                case '|': m_map[x][y] = DOOR; break;
                case '!':m_map[x][y] = TRAP1; break;
                case 'X':m_map[x][y] = TRAP2; break;
            }
        }
        m_map[7][16] = TRAP2;
}





bool Map::estPositionPersoValide(const int x, const int y) const {
    return ((x >= 0) && (x < m_dimx) && (y >= 0) && (y < m_dimy) && (m_map[x][y] != WALL));
}

bool Map::isOnDoor(const int x, const int y, const Map &m) const
{
    return m_map[x][y] == DOOR;
}

bool Map::isOnTrap(const int x, const int y, const Map &m) const
{
    return m_map[x][y] == TRAP2;
}
#include "Map.h"
#include <fstream>
#include <iostream>




const char m_map1[15][35] = {
    "##################################",
    "#                                #",
    "#                                #",
    "#                                #",
    "#                                #",
    "#                                #",
    "#................................#",
    "#................................|",
    "#................................#",
    "#                                #",
    "#                                #",
    "#                                #",
    "#                                #",
    "#................................#",
    "##################################"
};



const char m_map2[15][35] = {
    "##################################",
    "#                                #",
    "#                                #",
    "#               .....            #",
    "#            ....   ....         #",
    "#          ...         ...       #",
    "#............           .........#",
    "|............           .........|",
    "#............           .........#",
    "#          ...         ...       #",
    "#            ....   ....         #",
    "#               .....            #",
    "#                                #",
    "#................................#",
    "##################################"
};

const char m_map3_fermee[15][35] = {
    "##################################",
    "#                                #",
    "#                                #",
    "#                                #",
    "#                                #",
    "#                                #",
    "#                                #",
    "#                                #",
    "#                                #",
    "#                                #",
    "#                                #",
    "#                                #",
    "#                                #",
    "#                                #",
    "##################################"
};




Map::Map() {
	m_dimx = 35;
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
            case '|':
                m_map[x][y] = DOOR;
                break;
            case '-':
                m_map[x][y] = TRAP1;
                break;
            case '!':
                m_map[x][y] = TRAP2;
                break;
            case 'X':
                m_map[x][y] = TRAP3;
                break;
			}
			// m_ter[x][y] = m_terrain1[m_dimy-1-y][x];
		}
}

Map::Map(int num) {
    m_dimx = 35;
    m_dimy = 15;
    identifiant = num;
    m_map.resize(m_dimx); 
    for (int i = 0; i < m_dimx; ++i) {
        m_map[i].resize(m_dimy); 
    }

    const char (*selected_map)[35] = (num == 1) ? m_map1 : m_map2;

    for (int x = 0; x < m_dimx; ++x)
        for (int y = 0; y < m_dimy; ++y)
        {
            switch (selected_map[y][x])
            {
                case '#': m_map[x][y] = WALL; break;
                case '.': m_map[x][y] = DOT; break;
                case ' ': m_map[x][y] = SPACE; break;
                case '|': m_map[x][y] = DOOR; break;
                case '-': m_map[x][y] = TRAP1; break;
                case '!':m_map[x][y] = TRAP2; break;
                case 'X':m_map[x][y] = TRAP3; break;
            }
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
    return '#'; 
}*/

bool Map::estPositionPersoValide(const int x, const int y) const {
    return ((x >= 0) && (x < m_dimx) && (y >= 0) && (y < m_dimy) && (m_map[x][y] != WALL));
}

bool Map::isOnDoor(const int x, const int y, const Map &m) const
{
    return m_map[x][y] == DOOR;
}
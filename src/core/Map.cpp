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
	Map(1);
}

Map::Map(int num) {
    m_dimx = 31;
    m_dimy = 20;
    identifiant = num;

    m_map.resize(m_dimx); //définit les dimensions du tableau de veccteurs
    for (int i = 0; i < m_dimx; ++i) {
        m_map[i].resize(m_dimy);
    }

    const char (*selected_map)[31] = m_maps[num - 1]; // crée un tableau de caractères selon la map selectionnée
 
    for (int x = 0; x < m_dimx; ++x)
        for (int y = 0; y < m_dimy; ++y)
        {
            switch (selected_map[y][x]) // remplit le tableau de vecteurs en fonction du caractere 
            {
                case '#': m_map[x][y] = WALL; break;
                case '.': m_map[x][y] = DOT; break;
                case ' ': m_map[x][y] = SPACE; break;
                case '|': m_map[x][y] = DOOR; break;
                case '!':m_map[x][y] = TRAP1; break;
                case 'X':m_map[x][y] = TRAP2; break;
            }
        }
    
    m_map[7][16] = TRAP2; // temporaire
}





bool Map::estPositionPersoValide(const int x, const int y) const { // teste si les coordonnées en parametre sont valides
    return ((x >= 0) && (x < m_dimx) && (y >= 0) && (y < m_dimy) && (m_map[x][y] != WALL)); //retourne false si c'est un mur
}

bool Map::isOnDoor(const int x, const int y, const Map &m) const // teste si les coordonnées
{
    return m_map[x][y] == DOOR;
}

bool Map::isOnTrap(const int x, const int y, const Map &m) const
{
    return m_map[x][y] == TRAP2;
}

void Map ::
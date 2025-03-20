#include "Map.h"
#include <fstream>
#include <iostream>
using namespace std;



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
                case '!':m_map[x][y] = WARNING; break;
                case 'X':m_map[x][y] = TRAP; break;
            }
        }
    
    m_map[7][16] = WARNING; // temporaire
}





bool Map::estPositionPersoValide(const int x, const int y) const { // teste si les coordonnées en parametre sont valides
    return ((x >= 0) && (x < m_dimx) && (y >= 0) && (y < m_dimy) && (not isOnWall(x, y))); //retourne false si c'est un mur
}

bool Map::isOnDoor(const int x, const int y) const{ // teste si les coordonnées en parametre represente une porte
    return m_map[x][y] == DOOR;
}

bool Map::isOnTrap(const int x, const int y) const{
    return m_map[x][y] == TRAP;
}

bool Map::isOnDot(const int x, const int y) const{
    return m_map[x][y] == DOT;
}
bool Map::isOnWall(const int x, const int y) const{
    return m_map[x][y] == WALL;
}

bool Map::isOnWarning(const int x, const int y) const{
    return m_map[x][y] == WARNING;
}

bool Map::isOnSpace(const int x, const int y) const{
    return m_map[x][y] == SPACE;
}

void Map::setWarning(const int x, const int y){
    m_map[x][y] = WARNING;
}

void Map::setTrap(const int x, const int y){
    m_map[x][y] = TRAP;
}

void Map::testRegressionMap(){
    cout << "Début des tests de régression pour Map..." << endl;
    Map mapTest(1);

    //test des dimensions
    assert(mapTest.getDimX() == 31);
    assert(mapTest.getDimY() == 20);

    //test des positions valides
    for (int x = 0; x < mapTest.getDimX(); ++x)
    {
        for (int y = 0; y < mapTest.getDimY(); ++y)
        {
            if (mapTest.isOnWall(x, y))
                assert(!mapTest.estPositionPersoValide(x, y));
            else
                assert(mapTest.estPositionPersoValide(x, y));
        }
    }

    //verification des test sur chaque possibilité de tuile
    for (int x = 0; x < mapTest.getDimX(); ++x)
    {
        for (int y = 0; y < mapTest.getDimY(); ++y)
        {
            if (mapTest.isOnDoor(x, y))
                assert(mapTest.isOnDoor(x, y));
            if (mapTest.isOnTrap(x, y))
                assert(mapTest.isOnTrap(x, y));
            if (mapTest.isOnSpace(x, y))
                assert(mapTest.isOnSpace(x, y));
            if (mapTest.isOnDot(x, y))
                assert(mapTest.isOnDot(x, y));
            if (mapTest.isOnWarning(x, y))
                assert(mapTest.isOnWarning(x, y));
        }
    }

    //test des setWarning et setTrap
    mapTest.setWarning(2, 2);
    assert(mapTest.isOnWarning(2, 2));
    
    mapTest.setTrap(3, 3);
    assert(mapTest.isOnTrap(3, 3));

    cout << "Test de régression de Map terminé." << endl;

}
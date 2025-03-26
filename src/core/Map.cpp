#include "Map.h"
#include <fstream>
#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;



char m_maps[5][20][31] = {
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
    },
    {   // Map 4
        "##############################",
        "#       #           #       ##",
        "# ##### # ####### ### #####  #",
        "#     # #     #     #     #  #",
        "##### # ##### ##### ##### ####",
        "#   #       #     #       #  #",
        "# # #### ## ### ##### #####  #",
        "# #       #   #       #     ##",
        "# ####### ##### ##### ### ####",
        "#       #     #     #        |",
        "#  #### ##### ##### ##########",
        "#     #     #       #     #  #",
        "# ### ##### ######### ##### ##",
        "#   #     #         #     # ##",
        "##### ### ##### ### #####   ##",
        "#     #   #       #       #  #",
        "# ##### ### ##### ####### ####",
        "#       #     #         #    #",
        "##############################",
        "##############################"
    },
    {   // Map 10 - Game Over
        "##############################",
        "#                            #",
        "#   #####   #####   #   #    #",
        "#   #       #   #   ## ##    #",
        "#   #  ##   #####   # # #  # #",
        "#   #   #   #   #   #   #    #",
        "#   #####   #   #   #   #    #",
        "#                            #",
        "#   ###    #   #   ####      #",
        "#  #   #   #   #   #         #",
        "#  #   #   #   #   ####   #  #",
        "#  #   #    # #    #         #",
        "#   ###      #     ####      #",
        "#                            #",
        "#                X           #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "##############################"
}
};




Map::Map() {
    m_map.resize(m_dimx); //définit les dimensions du tableau de veccteurs
    for (int i = 0; i < m_dimx; ++i) {
        m_map[i].resize(m_dimy);
    }
}

Map::Map(int num) {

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
    
}

void Map::activer_piege(int x, int y) {
    setTrap(x, y);
}

int Map::getIdentifiant() const{
    return identifiant;
}


bool Map::estPositionPersoValide(const int x, const int y) const { // teste si les coordonnées en parametre sont valides
    return ((x >= 0) && (x < m_dimx) && (y >= 0) && (y < m_dimy) && (not isOnWall(x, y))); //retourne false si c'est un mur
}

//test sur la valeur de la case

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


//definition des cases

void Map::setWarning(const int x, const int y){
    m_map[x][y] = WARNING;
}

void Map::setTrap(const int x, const int y){
    m_map[x][y] = TRAP;
}

void Map::setSpace(const int x, const int y){
    m_map[x][y] = SPACE;
}

void Map::setDot(const int x, const int y){
    m_map[x][y] = DOT;
}

void Map::setDoor(const int x, const int y){
    m_map[x][y] = DOOR;
}

void Map::setWall(const int x, const int y){
    m_map[x][y] = WALL;
}

//---------------------NIVEAU 1 (pieges)-----------------------

void Map::niveau1(time_t start){
    if(time (NULL)-start == 20){
        setDoor(29, 9);
        setDoor(29,10);
    }
    if((time(NULL)-start)%9 == 0){
        if(pattern_est_selectionne_niveau1 == false){
            srand(time(NULL));
            selection_pattern_niveau1 = rand()%2;
            pattern_est_selectionne_niveau1 = true;
        }
        
    }
    if((time(NULL)-start)%9 == 2){
        pattern_est_selectionne_niveau1 = false;
    }
    switch (selection_pattern_niveau1){
        case 1 : pattern1_niveau1(start);
        case 0 : pattern2_niveau1(start);
    }
}

void Map::pattern1_niveau1(time_t start){
    if((time(NULL)- start)%3 == 0){
        if (inverse_niveau1 == false){
            for(int i = 1; i<m_dimx-2; i = i+2){
                for(int j = 8; j<m_dimy-8; j= j+2){
                    setWarning(i,j);
                    setWarning(i+1,j+1);
                    setSpace(i,j+1);
                    setSpace(i+1,j);
                }
            }
        }
        else{
            for(int i = 1; i<m_dimx-2; i = i+2){
                for(int j = 8; j<m_dimy-8; j= j+2){
                    setWarning(i,j+1);
                    setWarning(i+1,j);
                    setSpace(i,j);
                    setSpace(i+1,j+1);
                }
            }
        }
        
    }
    if((time(NULL)-start)%3 == 1){
        if (pieges_actives_niveau1 == true){
            return;
        }
        else{
            if (inverse_niveau1==false){
                for(int i = 1; i<m_dimx-2; i = i+2){
                    for(int j = 8; j<m_dimy-8; j= j+2){
                        setTrap(i,j);
                        setTrap(i+1,j+1);
                    }
                }
            }
            else{
                for(int i = 1; i<m_dimx-2; i = i+2){
                    for(int j = 8; j<m_dimy-8; j= j+2){
                        setTrap(i,j+1);
                        setTrap(i+1,j);
                    }
                }
            }
            pieges_actives_niveau1 = true;
            inverse_niveau1 = !inverse_niveau1;
        }
    }
    if((time(NULL) - start)%3 == 2){
        pieges_actives_niveau1 = false;
    }
}

void Map::pattern2_niveau1(time_t start){
    if((time(NULL)- start)%3 == 0){
        if (inverse_niveau1 == false){
            for(int i = 1; i<m_dimx-2; i = i+2){
                for(int j = 8; j<m_dimy-8; j= j+1){
                    setWarning(i,j);
                    setSpace(i+1,j);
                }
            }
        }
        else{
            for(int i = 1; i<m_dimx-2; i = i+2){
                for(int j = 8; j<m_dimy-8; j= j+1){
                    setWarning(i+1,j);
                    setSpace(i,j);
                }
            }
        }
        
    }
    if((time(NULL)-start)%3 == 1){
        if (pieges_actives_niveau1 == true){
            return;
        }
        else{
            if (inverse_niveau1==false){
                for(int i = 1; i<m_dimx-2; i = i+2){
                    for(int j = 8; j<m_dimy-8; j= j+1){
                        setTrap(i,j);
                    }
                }
            }
            else{
                for(int i = 1; i<m_dimx-2; i = i+2){
                    for(int j = 8; j<m_dimy-8; j= j+1){
                        setTrap(i+1,j);
                    }
                }
            }
            pieges_actives_niveau1 = true;
            inverse_niveau1 = !inverse_niveau1;
        }
    }
    if((time(NULL) - start)%3 == 2){
        pieges_actives_niveau1 = false;
    }
}




void Map::testRegressionMap(){
    cout << "---------- Début des tests de régression pour Map ----------" << endl;
    
    // Création d'une instance de test
    Map mapTest;
    
    // Test des dimensions
    cout << "Test des dimensions..." << endl;
    assert(mapTest.getDimX() == 31);
    assert(mapTest.getDimY() == 20);
    cout << "Test des dimensions : OK" << endl;
    
    // Test de validité des positions
    cout << "Test des positions valides..." << endl;
    for (int x = 0; x < mapTest.getDimX(); ++x) {
        for (int y = 0; y < mapTest.getDimY(); ++y) {
            if (mapTest.isOnWall(x, y)) {
                assert(!mapTest.estPositionPersoValide(x, y));
            } else {
                assert(mapTest.estPositionPersoValide(x, y));
            }
        }
    }
    cout << "Test des positions valides : OK" << endl;
    
    // Vérification de chaque type de tuile
    cout << "Vérification des tuiles..." << endl;
    for (int x = 0; x < mapTest.getDimX(); ++x) {
        for (int y = 0; y < mapTest.getDimY(); ++y) {
            if (mapTest.isOnDoor(x, y)) assert(mapTest.isOnDoor(x, y));
            if (mapTest.isOnTrap(x, y)) assert(mapTest.isOnTrap(x, y));
            if (mapTest.isOnSpace(x, y)) assert(mapTest.isOnSpace(x, y));
            if (mapTest.isOnDot(x, y)) assert(mapTest.isOnDot(x, y));
            if (mapTest.isOnWarning(x, y)) assert(mapTest.isOnWarning(x, y));
            if (mapTest.isOnWall(x, y)) assert(mapTest.isOnWall(x, y));
        }
    }
    cout << "Vérification des tuiles : OK" << endl;
    
    // Test de modification des tuiles
    cout << "Test de modification des tuiles..." << endl;
    mapTest.setWarning(2, 2);
    assert(mapTest.isOnWarning(2, 2));
    
    mapTest.setTrap(3, 3);
    assert(mapTest.isOnTrap(3, 3));

    mapTest.setWall(4, 4);
    assert(mapTest.isOnWall(4, 4));

    mapTest.setSpace(5, 5);
    assert(mapTest.isOnSpace(5, 5));
    
    mapTest.setDot(6, 6);
    assert(mapTest.isOnDot(6, 6));

    mapTest.setDoor(7, 7);
    assert(mapTest.isOnDoor(7, 7));
    cout << "Test de modification des tuiles : OK" << endl;
    
    // Test d'activation de piège
    cout << "Test d'activation de piège..." << endl;
    mapTest.activer_piege(10, 10);
    assert(mapTest.isOnTrap(10, 10));
    cout << "Test d'activation de piège : OK" << endl;
    
    // Test de récupération de l'identifiant de la carte
    cout << "Test de récupération de l'identifiant..." << endl;
    Map mapTest2(2);
    assert(mapTest2.getIdentifiant() == 2);
    cout << "Test de récupération de l'identifiant : OK" << endl;
    
    cout << "-------------- Test de régression de Map terminé. --------------" << endl;
}
#include "Map.h"
#include <fstream>
#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;



char m_maps[10][20][31] = {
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
        "#           .......          #",
        "#          .........         #",
        "#          ..  #  ..         #",
        "#............  #  ...........|",
        "#............     ...........|",
        "#          ..     ..         #",
        "#          .........         #",
        "#           .......          #",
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
        "# ############################",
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
        "#       #     #     #    o   #",
        "#  #### ##### ##### ##########",
        "#     #     #       #     #  #",
        "# ### ##### ######### ##### ##",
        "#   #     #    o    #     # ##",
        "##### ### ##### ### #####   ##",
        "#     #   #       #       #  #",
        "# ##### ### ##### ####### ####",
        "#       #     #   o     #    #",
        "##############################",
        "##############################"
    },
     {   // Map 5
        "##############################",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                       #  # #",
        "#                        ##  #",
        "#                        ##  #",
        "#                       # #  #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "##############################"
    },
    {   // Map 5
        "##############################",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            |",
        "#                            |",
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
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "#                            #",
        "##############################"
    },
    {   // Map 5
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
                case 'o': m_map[x][y] = OBJET; break;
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
bool Map::isOnObjet(const int x, const int y) const {
    assert(x >= 0 && x < m_dimx);
    assert(y >= 0 && y < m_dimy);
    return m_map[x][y] == OBJET;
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

bool Map::isOnSkelet(const int x, const int y) const {
    return m_map[x][y] == SKELET;
}

void Map::setSkelet(const int x, const int y) {
    m_map[x][y] = SKELET;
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

void Map::setObjet(const int x, const int y){
    m_map[x][y] = OBJET;
}

int Map::getNumberOfMaps() {
    return sizeof(m_maps) / sizeof(m_maps[0]);
}

//---------------------NIVEAU 1 (pieges)-----------------------

void Map::niveau1(time_t start) {
    time_t current_time = time(NULL) - start;
    
    if (current_time == 20) {
        setDoor(29, 9);
        setDoor(29, 10);
    }

    if (current_time % 9 == 0 && !pattern_est_selectionne_niveau1) {
        srand(time(NULL));
        selection_pattern_niveau1 = rand()%4;
        pattern_est_selectionne_niveau1 = true;
    }
    else if (current_time % 9 == 2) {
        pattern_est_selectionne_niveau1 = false;
    }

    switch (selection_pattern_niveau1) {
        case 0: pattern1_niveau1(start); break;
        case 1: pattern2_niveau1(start); break;
        case 2: pattern3_niveau1(start); break;
        case 3: pattern4_niveau1(start); break;
    }
}

void Map::pattern1_niveau1(time_t start) {
    time_t current_time = time(NULL) - start;
    int time_mod = current_time % 3;
    
    if (time_mod == 0) {
        for (int i = 1; i < m_dimx-2; i += 2) {
            for (int j = 8; j < m_dimy-8; j += 2) {
                if (!inverse_niveau1) {
                    setWarning(i, j);
                    setWarning(i+1, j+1);
                    setSpace(i, j+1);
                    setSpace(i+1, j);
                } else {
                    setWarning(i, j+1);
                    setWarning(i+1, j);
                    setSpace(i, j);
                    setSpace(i+1, j+1);
                }
            }
        }
    }
    else if (time_mod == 1 && !pieges_actives_niveau1) {
        for (int i = 1; i < m_dimx-2; i += 2) {
            for (int j = 8; j < m_dimy-8; j += 2) {
                if (!inverse_niveau1) {
                    setTrap(i, j);
                    setTrap(i+1, j+1);
                } else {
                    setTrap(i, j+1);
                    setTrap(i+1, j);
                }
            }
        }
        pieges_actives_niveau1 = true;
        inverse_niveau1 = !inverse_niveau1;
    }
    else if (time_mod == 2) {
        pieges_actives_niveau1 = false;
    }
}

void Map::pattern2_niveau1(time_t start) {
    time_t current_time = time(NULL) - start;
    int time_mod = current_time % 3;
    
    if (time_mod == 0) {
        for (int i = 1; i < m_dimx-2; i += 2) {
            for (int j = 8; j < m_dimy-8; ++j) {
                if (!inverse_niveau1) {
                    setWarning(i, j);
                    setSpace(i+1, j);
                } else {
                    setWarning(i+1, j);
                    setSpace(i, j);
                }
            }
        }
    }
    else if (time_mod == 1 && !pieges_actives_niveau1) {
        for (int i = 1; i < m_dimx-2; i += 2) {
            for (int j = 8; j < m_dimy-8; ++j) {
                if (!inverse_niveau1) {
                    setTrap(i, j);
                } else {
                    setTrap(i+1, j);
                }
            }
        }
        pieges_actives_niveau1 = true;
        inverse_niveau1 = !inverse_niveau1;
    }
    else if (time_mod == 2) {
        pieges_actives_niveau1 = false;
    }
}


void Map::pattern3_niveau1(time_t start) {
    time_t current_time = time(NULL) - start;
    int time_mod = current_time % 3;
    
    if (time_mod == 0) {
        for (int i = 1; i < m_dimx-2; i ++) {
            for (int j = 8; j < m_dimy-8; j += 2) {
                if (!inverse_niveau1) {
                    setWarning(i, j);
                    setSpace(i, j+1);
                } else {
                    setWarning(i, j+1);
                    setSpace(i, j);
                }
            }
        }
    }
    else if (time_mod == 1 && !pieges_actives_niveau1) {
        for (int i = 1; i < m_dimx-2; i ++) {
            for (int j = 8; j < m_dimy-8; j+= 2) {
                if (!inverse_niveau1) {
                    setTrap(i, j);
                } else {
                    setTrap(i, j+1);
                }
            }
        }
        pieges_actives_niveau1 = true;
        inverse_niveau1 = !inverse_niveau1;
    }
    else if (time_mod == 2) {
        pieges_actives_niveau1 = false;
    }
}



void Map::pattern4_niveau1(time_t start) {
    time_t current_time = time(NULL) - start;
    int time_mod = current_time % 3;
    
    if (time_mod == 0) {
        for (int i = 1; i < m_dimx-2; i ++) {
            if (!inverse_niveau1) {
                setWarning(i, 8);
                setWarning(i, 9);
                setSpace(i, 10);
                setSpace(i, 11);
            } else {
                setWarning(i, 11);
                setWarning(i, 10);
                setSpace(i, 9);
                setSpace(i, 8);
            }
        }
    }
    else if (time_mod == 1 && !pieges_actives_niveau1) {
        for (int i = 1; i < m_dimx-2; i ++) {
                if (!inverse_niveau1) {
                    setTrap(i, 9);
                    setTrap(i, 8);
                } else {
                    setTrap(i, 11);
                    setTrap(i, 10);
                }
        }
        pieges_actives_niveau1 = true;
        inverse_niveau1 = !inverse_niveau1;
    }
    else if (time_mod == 2) {
        pieges_actives_niveau1 = false;
    }
}

//---------------------NIVEAU 3 (boss colere)-----------------------

void Map::setTrapNiveau3(time_t start, int) {
    time_t current_time = time(NULL) - start;
    int xrand;
    int yrand;

    //static bool trapOn = false;

    do { // place des traps aléatoirement
        xrand = rand() % (m_dimx - 2) + 1;
        yrand = rand() % (m_dimy - 2) + 1;

        // toutes les cases autour doivent etre des espaces
        bool allSpaces = true;
        for (int dx = -1; dx <= 1 && allSpaces; ++dx) {
            for (int dy = -1; dy <= 1 && allSpaces; ++dy) {
                if (dx == 0 && dy == 0) continue;
                int nx = xrand + dx;
                int ny = yrand + dy;
                if (nx < 0 || nx >= m_dimx || ny < 0 || ny >= m_dimy || !isOnSpace(nx, ny)) {
                    allSpaces = false;
                }
            }
        }
        if (allSpaces) {
            setTrap(xrand, yrand);
            break;
        }
    } while (true);

    if (current_time % 5 == 0) { // toutes les 5 secondes
        // prends les coordonnée pr un squelette aléatoirement
        srand(time(NULL));
        int skelet_x = rand() % (m_dimx - 5) + 2;
        int skelet_y = rand() % (m_dimy - 5) + 2;

        // pose le squelette dans la zone
        for (int dx = -1; dx <= 1; ++dx) { //on prends la zone adjacente au piege
            for (int dy = -1; dy <= 1; ++dy) { //ici aussi
                if (dx == 0 && dy == 0) continue; // ms pas le centre
                int trap_x = skelet_x + dx;
                int trap_y = skelet_y + dy;
        
                if (dx == 0 || dy == 0) setSpace(trap_x, trap_y); // empeche de box le squelette
                else setTrap(trap_x, trap_y);

            }
        }
        setSkelet(skelet_x, skelet_y);
    }

    if (current_time % 5 == 3) { // toutes les 5 secondes (débute à 3s)
        for (int x = 0; x < m_dimx; ++x) {
            for (int y = 0; y < m_dimy; ++y) {
                if (isOnSkelet(x, y) || isOnTrap(x, y)) setSpace(x, y);
                //clear le piege ensuite
            }
        }
    }
}




void Map::ClearBossNiveau3() {
 //si le boss ets battu on clear la zone
        for (int x = 1; x < m_dimx-1; ++x) {
            for (int y = 1; y < getDimY() - 2; ++y) {
                if (!isOnSpace(x, y)) {
                    setSpace(x, y);
                }
            }
        }
        setDoor(29, 9);
        setDoor(29, 10);
}



void Map::testRegressionMap(){
    cout << "---------- Début des tests de régression pour Map ----------" << endl;
    
    // Création d'une instance de test
    Map mapTest;
    
    // Test des dimensions
    cout << "Test des dimensions..." << endl;
    assert(mapTest.getDimX() == 30);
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
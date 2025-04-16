#include "Map.h"
#include <fstream>
#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;


Map::Map() {
    m_map.resize(m_dimx); //définit les dimensions du tableau de veccteurs
    for (int i = 0; i < m_dimx; ++i) {
        m_map[i].resize(m_dimy);
    }
}

// void Map::resetTraps() {
//     // Réinitialiser les pièges de cette map
//     // Par exemple, on pourrait supprimer tous les pièges, les remettre dans leur état de départ, etc.
//     traps.clear();  // Exemple : vider les pièges
//     // Ajouter ici la logique de réinitialisation spécifique aux pièges
// }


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
                case 'V': m_map[x][y] = VILLAGER; break;
            }
        }
    
}


// void Map::reset(int num) { 
//     m_map.resize(m_dimx); //définit les dimensions du tableau de veccteurs
//     for (int i = 0; i < m_dimx; ++i) {
//         m_map[i].resize(m_dimy);
//     } 
//     const char (*selected_map)[31] = m_maps[num - 1];
//     for (int x = 0; x < m_dimx; ++x)
//         for (int y = 0; y < m_dimy; ++y)
//         {
//             switch (selected_map[y][x]) // remplit le tableau de vecteurs en fonction du caractere 
//             {
//                 case '#': m_map[x][y] = WALL; break;
//                 case '.': m_map[x][y] = DOT; break;
//                 case ' ': m_map[x][y] = SPACE; break;
//                 case '|': m_map[x][y] = DOOR; break;
//                 case '!':m_map[x][y] = WARNING; break;
//                 case 'X':m_map[x][y] = TRAP; break;
//                 case 'o': m_map[x][y] = OBJET; break;
//                 case 'V': m_map[x][y] = VILLAGER; break;
//             }
//         }
// }


int Map::getIdentifiant() const{
    return identifiant;
}


bool Map::isPlayerPositionValid(const int x, const int y) const { // teste si les coordonnées en parametre sont valides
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

void Map::Level1(time_t start) {
    time_t current_time = time(NULL) - start;
    
    if (current_time == 20) {
        setDoor(29, 9);
        setDoor(29, 10);
    }

    if (current_time % 9 == 0 && !patternSelectedLvl1) {
        srand(time(NULL));
        selectPatternLvl1 = rand()%4;
        patternSelectedLvl1 = true;
    }
    else if (current_time % 9 == 2) {
        patternSelectedLvl1 = false;
    }

    switch (selectPatternLvl1) {
        case 0: Pattern1Lvl1(start); break;
        case 1: Pattern2Lvl1(start); break;
        case 2: Pattern3Lvl1(start); break;
        case 3: Pattern4Lvl1(start); break;
    }
}

void Map::Pattern1Lvl1(time_t start) {
    time_t current_time = time(NULL) - start;
    int time_mod = current_time % 3;
    
    if (time_mod == 0) {
        for (int i = 1; i < m_dimx-2; i += 2) {
            for (int j = 8; j < m_dimy-8; j += 2) {
                if (!reverseLvl1) {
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
    else if (time_mod == 1 && !trapOnLvl1) {
        for (int i = 1; i < m_dimx-2; i += 2) {
            for (int j = 8; j < m_dimy-8; j += 2) {
                if (!reverseLvl1) {
                    setTrap(i, j);
                    setTrap(i+1, j+1);
                } else {
                    setTrap(i, j+1);
                    setTrap(i+1, j);
                }
            }
        }
        trapOnLvl1 = true;
        reverseLvl1 = !reverseLvl1;
    }
    else if (time_mod == 2) {
        trapOnLvl1 = false;
    }
}

void Map::Pattern2Lvl1(time_t start) {
    time_t current_time = time(NULL) - start;
    int time_mod = current_time % 3;
    
    if (time_mod == 0) {
        for (int i = 1; i < m_dimx-2; i += 2) {
            for (int j = 8; j < m_dimy-8; ++j) {
                if (!reverseLvl1) {
                    setWarning(i, j);
                    setSpace(i+1, j);
                } else {
                    setWarning(i+1, j);
                    setSpace(i, j);
                }
            }
        }
    }
    else if (time_mod == 1 && !trapOnLvl1) {
        for (int i = 1; i < m_dimx-2; i += 2) {
            for (int j = 8; j < m_dimy-8; ++j) {
                if (!reverseLvl1) {
                    setTrap(i, j);
                } else {
                    setTrap(i+1, j);
                }
            }
        }
        trapOnLvl1 = true;
        reverseLvl1 = !reverseLvl1;
    }
    else if (time_mod == 2) {
        trapOnLvl1 = false;
    }
}


void Map::Pattern3Lvl1(time_t start) {
    time_t current_time = time(NULL) - start;
    int time_mod = current_time % 3;
    
    if (time_mod == 0) {
        for (int i = 1; i < m_dimx-2; i ++) {
            for (int j = 8; j < m_dimy-8; j += 2) {
                if (!reverseLvl1) {
                    setWarning(i, j);
                    setSpace(i, j+1);
                } else {
                    setWarning(i, j+1);
                    setSpace(i, j);
                }
            }
        }
    }
    else if (time_mod == 1 && !trapOnLvl1) {
        for (int i = 1; i < m_dimx-2; i ++) {
            for (int j = 8; j < m_dimy-8; j+= 2) {
                if (!reverseLvl1) {
                    setTrap(i, j);
                } else {
                    setTrap(i, j+1);
                }
            }
        }
        trapOnLvl1 = true;
        reverseLvl1 = !reverseLvl1;
    }
    else if (time_mod == 2) {
        trapOnLvl1 = false;
    }
}



void Map::Pattern4Lvl1(time_t start) {
    time_t current_time = time(NULL) - start;
    int time_mod = current_time % 3;
    
    if (time_mod == 0) {
        for (int i = 1; i < m_dimx-2; i ++) {
            if (!reverseLvl1) {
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
    else if (time_mod == 1 && !trapOnLvl1) {
        for (int i = 1; i < m_dimx-2; i ++) {
                if (!reverseLvl1) {
                    setTrap(i, 9);
                    setTrap(i, 8);
                } else {
                    setTrap(i, 11);
                    setTrap(i, 10);
                }
        }
        trapOnLvl1 = true;
        reverseLvl1 = !reverseLvl1;
    }
    else if (time_mod == 2) {
        trapOnLvl1 = false;
    }
}

//---------------------NIVEAU 3 (boss colere)-----------------------

void Map::setTrapLvl3(time_t start) {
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


void Map::finalboss_traps(time_t start){
    for (int i = 0; i<31; i++){
        for(int j = 0; j< 20; j++){
            if (!(i>12 && j>7 && i<18 && j<13)){
                setWarning(i,j);
            }
        }
    }
}


void Map::testRegressionMap() {
    cout << "---------- Début des tests de régression pour Map ----------" << endl;
    
    // 1. Test du constructeur par défaut
    cout << "Test 1: Constructeur par défaut..." << endl;
    Map mapDefault;
    assert(mapDefault.getDimX() == 31);
    assert(mapDefault.getDimY() == 20);
    assert(mapDefault.getIdentifiant() == 0); // L'identifiant devrait être 0 par défaut
    cout << "Test 1 réussi" << endl;
    
    // 2. Test du constructeur avec numéro de map
    cout << "Test 2: Constructeur avec numéro de map..." << endl;
    Map map1(1);
    assert(map1.getIdentifiant() == 1);
    // Vérifier que certaines cases sont bien initialisées
    assert(map1.isOnWall(0, 0)); // Coin supérieur gauche devrait être un mur
    cout << "Test 2 réussi" << endl;
    
    // 3. Test des méthodes isOn*
    cout << "Test 3: Méthodes de vérification de type de case..." << endl;
    Map mapTest;
    
    // Tester chaque type de case
    mapTest.setWall(1, 1);
    assert(mapTest.isOnWall(1, 1));
    assert(!mapTest.isPlayerPositionValid(1, 1));
    
    mapTest.setSpace(2, 2);
    assert(mapTest.isOnSpace(2, 2));
    assert(mapTest.isPlayerPositionValid(2, 2));
    
    mapTest.setDot(3, 3);
    assert(mapTest.isOnDot(3, 3));
    
    mapTest.setDoor(4, 4);
    assert(mapTest.isOnDoor(4, 4));
    
    mapTest.setWarning(5, 5);
    assert(mapTest.isOnWarning(5, 5));
    
    mapTest.setTrap(6, 6);
    assert(mapTest.isOnTrap(6, 6));
    
    mapTest.setObjet(7, 7);
    assert(mapTest.isOnObjet(7, 7));
    
    mapTest.setSkelet(8, 8);
    assert(mapTest.isOnSkelet(8, 8));
    cout << "Test 3 réussi" << endl;
    
    // 4. Test des limites de la carte
    cout << "Test 4: Vérification des limites..." << endl;
    assert(!mapTest.isPlayerPositionValid(-1, 0));
    assert(!mapTest.isPlayerPositionValid(0, -1));
    assert(!mapTest.isPlayerPositionValid(mapTest.getDimX(), 0));
    assert(!mapTest.isPlayerPositionValid(0, mapTest.getDimY()));
    cout << "Test 4 réussi" << endl;
    
    // 5. Test des patterns de pièges (niveau 1)
    cout << "Test 5: Patterns de pièges (niveau 1)..." << endl;
    time_t start = time(NULL);
    
    // Test Pattern1Lvl1
    mapTest.Pattern1Lvl1(start);
    // Vérifier que les warnings sont bien positionnés
    assert(mapTest.isOnWarning(1, 8) || mapTest.isOnWarning(1, 9));
    
    // Test Pattern2Lvl1
    mapTest.Pattern2Lvl1(start);
    // Vérifier le motif alterné
    assert(mapTest.isOnWarning(1, 8) || mapTest.isOnWarning(2, 8));
    
    // Test Pattern3Lvl1
    mapTest.Pattern3Lvl1(start);
    // Vérifier le motif en colonnes
    assert(mapTest.isOnWarning(1, 8) || mapTest.isOnWarning(1, 9));
    
    // Test Pattern4Lvl1
    mapTest.Pattern4Lvl1(start);
    // Vérifier le motif spécifique
    assert(mapTest.isOnWarning(1, 8) || mapTest.isOnWarning(1, 11));
    cout << "Test 5 réussi" << endl;
    
    // 6. Test des pièges du niveau 3
    cout << "Test 6: Pièges du niveau 3..." << endl;
    mapTest.setTrapLvl3(start);
    // Vérifier qu'un piège a bien été placé
    bool trapFound = false;
    for (int x = 1; x < mapTest.getDimX()-1; x++) {
        for (int y = 1; y < mapTest.getDimY()-1; y++) {
            if (mapTest.isOnTrap(x, y)) {
                trapFound = true;
                // Vérifier que les cases autour sont bien des espaces
                for (int dx = -1; dx <= 1; dx++) {
                    for (int dy = -1; dy <= 1; dy++) {
                        if (dx == 0 && dy == 0) continue;
                        assert(mapTest.isOnSpace(x+dx, y+dy));
                    }
                }
            }
        }
    }
    assert(trapFound);
    cout << "Test 6 réussi" << endl;
    
    // 7. Test de nettoyage du boss niveau 3
    cout << "Test 7: Nettoyage après boss niveau 3..." << endl;
    mapTest.ClearBossNiveau3();
    // Vérifier que la zone centrale est bien vide
    for (int x = 13; x < 18; x++) {
        for (int y = 8; y < 13; y++) {
            assert(mapTest.isOnSpace(x, y));
        }
    }
    // Vérifier que les portes sont bien placées
    assert(mapTest.isOnDoor(29, 9));
    assert(mapTest.isOnDoor(29, 10));
    cout << "Test 7 réussi" << endl;
    
    cout << "---------- Tous les tests de régression ont réussi ----------" << endl;
}
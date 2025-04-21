#include "Map.h"
#include <fstream>
#include <iostream>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <cassert>
using namespace std;


static char m_maps[11][20][31] = {};

// Initialisation de la map grace à Json
static void initializeMaps() {
    ifstream ifs("assets/maps.json"); // Verifie le chemin d'accès
    if (!ifs.is_open()) {
        cerr << "Erreur : Impossible d'ouvrir le fichier maps.json" << endl;
        exit(EXIT_FAILURE);
    }

    rapidjson::IStreamWrapper isw(ifs);
    rapidjson::Document doc;
    doc.ParseStream(isw);

    if (!doc.IsObject()) {
        cerr << "Erreur : Format JSON invalide" << endl;
        exit(EXIT_FAILURE);
    }

    for (int mapIndex = 0; mapIndex < 11; ++mapIndex) {
        const string mapKey = to_string(mapIndex);
        if (!doc.HasMember(mapKey.c_str()) || !doc[mapKey.c_str()].IsArray()) {
            cerr << "Erreur : Carte " << mapIndex << " manquante ou invalide dans le JSON" << endl;
            exit(EXIT_FAILURE);
        }

        const auto& mapArray = doc[mapKey.c_str()];
        for (rapidjson::SizeType row = 0; row < mapArray.Size(); ++row) {
            const auto& rowString = mapArray[row].GetString();
            strncpy(m_maps[mapIndex][row], rowString, 31); // Removed .c_str()
        }
    }
}

Map::Map() {
    m_map.resize(m_dimx); // définit les dimensions du tableau de vecteurs
    for (int i = 0; i < m_dimx; ++i) {
        m_map[i].resize(m_dimy);
    }
}

Map::Map(int num) {
    identifiant = num;

    if (!mapsInitialized) {
        initializeMaps();
        mapsInitialized = true;
    }

    m_map.resize(m_dimx); // définit les dimensions du tableau de vecteurs
    for (int i = 0; i < m_dimx; ++i) {
        m_map[i].resize(m_dimy);
    }

    const char (*selected_map)[31] = m_maps[num - 1]; // crée un tableau de caractères selon la map sélectionnée

    for (int x = 0; x < m_dimx; ++x)
        for (int y = 0; y < m_dimy; ++y) {
            switch (selected_map[y][x]) // remplit le tableau de vecteurs en fonction du caractère
            {
                case '#': m_map[x][y] = WALL; break;
                case '.': m_map[x][y] = DOT; break;
                case ' ': m_map[x][y] = SPACE; break;
                case '|': m_map[x][y] = DOOR; break;
                case '!': m_map[x][y] = WARNING; break;
                case 'X': m_map[x][y] = TRAP; break;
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

bool Map::isOnSkull(const int x, const int y) const {
    return m_map[x][y] == SKULL;
}

void Map::setSkull(const int x, const int y) {
    m_map[x][y] = SKULL;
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
    srand(time(NULL));
    time_t current_time = time(NULL) - start;
    int xrand;
    int yrand;

    do { // place des traps aléatoirement
        for(int i =0;i<1;i++){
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
    }
    } while ((!(xrand == 22 && yrand == 10) && !(xrand == 23 && (yrand == 8 || yrand == 9 || yrand == 10)) && !(xrand == 24 && yrand == 10))); // coordo boss

    if (current_time % 3 == 0) { // Réduction de l'intervalle de 5 à 3
        // prends les coordonnée pr un squelette aléatoirement
        
        int skull_x = rand() % (m_dimx - 5) + 2;
        int skull_y = rand() % (m_dimy - 5) + 2;

        // pose le squelette dans la zone
        for (int dx = -1; dx <= 1; ++dx) { //on prends la zone adjacente au piege
            for (int dy = -1; dy <= 1; ++dy) { //ici aussi
                if (dx == 0 && dy == 0) continue; // ms pas le centre
                int trap_x = skull_x + dx;
                int trap_y = skull_y + dy;
        
                if (dx == 0 || dy == 0) setSpace(trap_x, trap_y); // empeche de box le squelette
                else setTrap(trap_x, trap_y);

            }
        }
        setSkull(skull_x, skull_y);
    }

    if (current_time % 6 == 2) { // Réduction de l'intervalle de 5 à 3
        for (int x = 0; x < m_dimx; ++x) {
            for (int y = 0; y < m_dimy; ++y) {
                if (isOnSkull(x, y) || isOnTrap(x, y)) setSpace(x, y);
                //clear le piege ensuitejuste 
            }
        }
    }
}


void Map::ClearBossFinal() {
    for (int x = 1; x < m_dimx-2; ++x) {
        for (int y = 1; y < getDimY() - 1; ++y) {
            if (!isOnSpace(x, y)) {
                setSpace(x, y);
            }
        }
    }
}



void Map::ClearBossNiveau3() {
 //si le boss ets battu on clear la zone
        for (int x = 1; x < m_dimx-2; ++x) {
            for (int y = 1; y < getDimY() - 1; ++y) {
                if (!isOnSpace(x, y)) {
                    setSpace(x, y);
                }
            }
        }
        setDoor(29, 9);
        setDoor(29, 10);
}

//---------------------NIVEAU FINAL -----------------------

void Map::setSkullFinalAdded(bool added) {
    skullFinalAdded = added;
}


void Map::finalboss_traps(time_t start, int phase) {
    srand(time(NULL));
    time_t current_time = time(NULL) - start;
    int time_mod = current_time % 3;
        if (!skullFinalAdded) {
        for (int i = 0; i<phase; i++) {
            int skull_x;
            int skull_y;
            do {
                skull_x = rand() % (m_dimx - 2) + 1;
                skull_y = rand() % (m_dimy - 2) + 1;
            } while ((skull_x > 12 && skull_y > 7 && skull_x < 18 && skull_y < 13) || isOnTrap(skull_x, skull_y) || isOnSkull(skull_x, skull_y) || isOnWall(skull_x, skull_y));
            setSkull(skull_x, skull_y);
        }
        skullFinalAdded = true;
    }
    if (time_mod == 0) {
        if (temp_final) {
            for (int i = 0; i < 5; i++) {
                int x;
                int y;
                do {
                    x = rand() % 28 + 1;
                    y = rand() % 17 + 2;
                } while ((x > 12 && y > 7 && x < 18 && y < 13) || isOnTrap(x, y) || isOnSkull(x, y) || isOnWall(x, y));
                tab_traps_final[i][0] = x;
                tab_traps_final[i][1] = y;
            }
            temp_final = false;
        }
        for (int i = 0; i < 5; i++) {
            setWarning(tab_traps_final[i][0], tab_traps_final[i][1]);
        }
    } else if (time_mod == 2) {
        for (int i = 0; i < 5; i++) {
            setTrap(tab_traps_final[i][0], tab_traps_final[i][1]);
            temp_final = true;
        }
    }

}


//---------------------TEST DE REGRESSION-----------------------


void Map::testRegressionMap() {
    cout << "---------- Début des tests de régression pour Map ----------" << endl;
    
    // 1. Test du constructeur par défaut
    cout << "Test 1: Constructeur par défaut..." << endl;
    Map mapDefault;
    assert(mapDefault.getDimX() == 31);
    assert(mapDefault.getDimY() == 20);
    assert(mapDefault.getIdentifiant() == 0);
    cout << "Test 1 réussi" << endl;
    
    // 2. Test du constructeur avec numéro de map
    cout << "Test 2: Constructeur avec numéro de map..." << endl;
    Map map1(1);
    assert(map1.getIdentifiant() == 1);
    assert(map1.isOnWall(0, 0));  // Coin
    assert(map1.isOnSpace(15, 11));  // Centre
    cout << "Test 2 réussi" << endl;
    
    // 3. Test des méthodes de vérification de cases
    cout << "Test 3: Méthodes isOn*..." << endl;
    Map mapTest;
    
    // Test de chaque type de case
    mapTest.setWall(5, 5);
    assert(mapTest.isOnWall(5, 5));
    
    mapTest.setSpace(6, 6);
    assert(mapTest.isOnSpace(6, 6));
    
    mapTest.setDot(7, 7);
    assert(mapTest.isOnDot(7, 7));
    
    mapTest.setDoor(8, 8);
    assert(mapTest.isOnDoor(8, 8));
    
    mapTest.setWarning(9, 9);
    assert(mapTest.isOnWarning(9, 9));
    
    mapTest.setTrap(10, 10);
    assert(mapTest.isOnTrap(10, 10));
    
    mapTest.setObjet(11, 11);
    assert(mapTest.isOnObjet(11, 11));
    
    mapTest.setSkull(12, 12);
    assert(mapTest.isOnSkull(12, 12));
    cout << "Test 3 réussi" << endl;
    
    // 4. Test de validation des positions
    cout << "Test 4: Validation des positions..." << endl;
    assert(mapTest.isPlayerPositionValid(1, 1));
    assert(!mapTest.isPlayerPositionValid(-1, 0));
    assert(!mapTest.isPlayerPositionValid(0, -1));
    assert(!mapTest.isPlayerPositionValid(50, 50));
    assert(!mapTest.isPlayerPositionValid(5, 5));  // Mur
    cout << "Test 4 réussi" << endl;    
    
    // 5. Test du nettoyage boss niveau 3
    cout << "Test 5: Nettoyage boss niveau 3..." << endl;
    mapTest.ClearBossNiveau3();

    bool all_spaces = true;
    
    for (int x = 1; x < mapTest.getDimX()-2; ++x) {
        for (int y = 1; y < mapTest.getDimY()-1; ++y) {
            if (!mapTest.isOnSpace(x, y)) {
                all_spaces = false;
                cout << "Erreur: La case (" << x << "," << y << ") n'est pas un espace" << endl;
                break;
            }
        }
        if (!all_spaces) break;
    }
    
    assert(all_spaces);
    
    // Vérification des portes
    assert(mapTest.isOnDoor(29, 9));
    assert(mapTest.isOnDoor(29, 10));
    
    cout << "Test 5 réussi" << endl;
    
    cout << "---------- Tous les tests de régression ont réussi ----------" << endl;
}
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

//constructeur par défaut
Map::Map() {
    m_map.resize(m_dimx); // définit les dimensions du tableau de vecteurs
    for (int i = 0; i < m_dimx; ++i) {
        m_map[i].resize(m_dimy);
    }
}

//constructeur avec paramètre
Map::Map(int num) {
    identifiant = num;

    //initialisation de la map
    if (!mapsInitialized) {
        initializeMaps();
        mapsInitialized = true;
    }

    //définition des dimensions du tableau de vecteurs
    m_map.resize(m_dimx);
    for (int i = 0; i < m_dimx; ++i) {
        //définition des dimensions du tableau de vecteurs
        m_map[i].resize(m_dimy);
    }

    //création d'un tableau de caractères selon la map sélectionnée
    const char (*selected_map)[31] = m_maps[num - 1];

    for (int x = 0; x < m_dimx; ++x)
        for (int y = 0; y < m_dimy; ++y) {
            //remplissage du tableau de vecteurs en fonction du caractère
            switch (selected_map[y][x]) 
            {
                case '#': m_map[x][y] = WALL; break; //mur
                case '.': m_map[x][y] = DOT; break; //point
                case ' ': m_map[x][y] = SPACE; break; //espace
                case '|': m_map[x][y] = DOOR; break; //porte
                case '!': m_map[x][y] = WARNING; break; //warning
                case 'X': m_map[x][y] = TRAP; break; //piège
                case 'o': m_map[x][y] = OBJET; break; //objet
                case 'V': m_map[x][y] = VILLAGER; break; //villageois
            }
        }
}



//obtention de l'identifiant
int Map::getIdentifiant() const{
    return identifiant;
}

//vérification de la validité des coordonnées
bool Map::isPlayerPositionValid(const int x, const int y) const { // teste si les coordonnées en parametre sont valides
    return ((x >= 0) && (x < m_dimx) && (y >= 0) && (y < m_dimy) && (not isOnWall(x, y))); //retourne false si c'est un mur
}

//vérification de la présence d'un objet
bool Map::isOnObjet(const int x, const int y) const {   
    return m_map[x][y] == OBJET;
}

//vérification de la présence d'une porte
bool Map::isOnDoor(const int x, const int y) const{ // teste si les coordonnées en parametre represente une porte
    return m_map[x][y] == DOOR;
}

//vérification de la présence d'un piège
bool Map::isOnTrap(const int x, const int y) const{
    return m_map[x][y] == TRAP;
}

//vérification de la présence d'un point
bool Map::isOnDot(const int x, const int y) const{
    return m_map[x][y] == DOT;
}

//vérification de la présence d'un mur
bool Map::isOnWall(const int x, const int y) const{
    return m_map[x][y] == WALL;
}

//vérification de la présence d'un warning
bool Map::isOnWarning(const int x, const int y) const{
    return m_map[x][y] == WARNING;
}

//vérification de la présence d'un espace
bool Map::isOnSpace(const int x, const int y) const{
    return m_map[x][y] == SPACE;
}

//vérification de la présence d'un crâne
bool Map::isOnSkull(const int x, const int y) const {
    return m_map[x][y] == SKULL;
}

//----------------- DEFINITION DES CASES -----------------

//placement d'un crâne
void Map::setSkull(const int x, const int y) {
    m_map[x][y] = SKULL;
}

//placement d'un warning
void Map::setWarning(const int x, const int y){
    m_map[x][y] = WARNING;
}

//placement d'un piège
void Map::setTrap(const int x, const int y){
    m_map[x][y] = TRAP;
}

//placement d'un espace
void Map::setSpace(const int x, const int y){
    m_map[x][y] = SPACE;
}

//placement d'un point
void Map::setDot(const int x, const int y){
    m_map[x][y] = DOT;
}

//placement d'une porte
void Map::setDoor(const int x, const int y){
    m_map[x][y] = DOOR;
}

//placement d'un mur
void Map::setWall(const int x, const int y){
    m_map[x][y] = WALL;
}

//placement d'un objet
void Map::setObjet(const int x, const int y){
    m_map[x][y] = OBJET;
}

//obtention du nombre de maps
int Map::getNumberOfMaps() {
    return sizeof(m_maps) / sizeof(m_maps[0]);
}

//---------------------NIVEAU 1 (pieges)-----------------------



void Map::Level1(time_t start) {
    time_t current_time = time(NULL) - start; // temps actuel
    
    if (current_time == 20) { // place des portes à 20 secondes
        setDoor(29, 9);
        setDoor(29, 10);
    }

    //sélection du motif toutes les 9 secondes
    if (current_time % 9 == 0 && !patternSelectedLvl1) {
        srand(time(NULL));
        selectPatternLvl1 = rand()%4;
        patternSelectedLvl1 = true;
    }
     /*remet le booléen à false 2s plus tard,
       pour que le motif change une seule fois
       toutes les 9 secondes*/
    else if (current_time % 9 == 2) {
        patternSelectedLvl1 = false;
    }

    // active les pièges en fonction du motif sélectionné
    switch (selectPatternLvl1) {
        case 0: Pattern1Lvl1(start); break;
        case 1: Pattern2Lvl1(start); break;
        case 2: Pattern3Lvl1(start); break;
        case 3: Pattern4Lvl1(start); break;
    }
}

// motif 1 (échiquier)
void Map::Pattern1Lvl1(time_t start) {
    time_t current_time = time(NULL) - start;
    int time_mod = current_time % 3;
    
    if (time_mod == 0) { // place les warnings toutes les 3 secondes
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
    else if (time_mod == 1 && !trapOnLvl1) { // place les pièges 1 sec plus tard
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

// motif 2 (lignes)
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

// motif 3 (colonnes)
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


// motif 4 (moitiés de terrain)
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

// nettoyage de la map du boss colere
void Map::ClearBossNiveau3() {
 //si le boss est battu on clear la zone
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

//affecte la valeur de skullFinalAdded
void Map::setSkullFinalAdded(bool added) {
    skullFinalAdded = added;
}

// placement des pièges et des crânes du boss final
void Map::finalboss_traps(time_t start, int phase) {
    srand(time(NULL));
    time_t current_time = time(NULL) - start;
    int time_mod = current_time % 3;
    if (!skullFinalAdded) { // place les crânes si pas encore placés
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
    if (time_mod == 0) { // place les pièges toutes les 3 secondes
        if (temp_final) { // si les pièges sont pas encore placés
            for (int i = 0; i < 5; i++) {
                int x;
                int y;
                do { // choisit une valeur aléatoire pour les coordonnées des pièges si valide
                    x = rand() % 28 + 1;
                    y = rand() % 17 + 2;
                } while ((x > 12 && y > 7 && x < 18 && y < 13) || isOnTrap(x, y) || isOnSkull(x, y) || isOnWall(x, y));
                tab_traps_final[i][0] = x;
                tab_traps_final[i][1] = y;
            }
            temp_final = false;
        }
        for (int i = 0; i < 5; i++) { // place les warnings une fois la valeur aléatoire choisie
            setWarning(tab_traps_final[i][0], tab_traps_final[i][1]);
        }
    } else if (time_mod == 2) {// place les pièges 2 secondes plus tard, et reinitialise temp_final
        for (int i = 0; i < 5; i++) {
            setTrap(tab_traps_final[i][0], tab_traps_final[i][1]);
            temp_final = true;
        }
    }

}

// nettoyage de la map du boss final
void Map::ClearBossFinal() {
    for (int x = 1; x < m_dimx-2; ++x) {
        for (int y = 1; y < getDimY() - 1; ++y) {
            if (!isOnSpace(x, y)) {
                setSpace(x, y);
            }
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
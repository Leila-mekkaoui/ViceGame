#include "Jeu.h"
#include <iostream>
#include <ctime>
using namespace std;

Jeu::Jeu() : ply(), mapIndex(3) {
    int numberOfMaps = Map::getNumberOfMaps();
    for (int i = 1; i <= numberOfMaps; ++i) {
        maps.emplace_back(i);
    }
}

void Jeu::setQuit(bool p){
    quit = p;
}

bool Jeu::getQuit() const{
    return quit;
}

bool Jeu::actionClavier(const char touche)
{
    Map& activeMap = maps[mapIndex];  // Récupérer la carte active

    switch (touche) // zqsd pour se déplacer, x pour quitter
    {
    case 'q':
        ply.gauche(activeMap);
        
        break;
    case 'd':
        ply.droite(activeMap);
        
        break;
    case 'z':
        ply.haut(activeMap);
        break;
    case 's':
        ply.bas(activeMap);
        break;
    case 'x':
        setQuit(true);
        break;

    case 'r':
        reset();
        break;
    }
    return true;
}

void Jeu::reset(){
    *this = Jeu();
}

void Jeu::actionsAutomatiques()
{
    time_t current_time = time(NULL);
    Map& map = maps[mapIndex]; // Utilisation de la référence pour modifier directement la carte active

    if (temp == false) {
        start = current_time;
        temp = true;
    }

    if (map.isOnDoor(ply.getX(), ply.getY())) {
        ply.teleportToOppositeDoor(map);  // TP aux bonnes coordonnées
        switchMap();  // Change la carte
        start = current_time;
    }

    else if (map.isOnTrap(ply.getX(), ply.getY()) && (current_time - temps_apres_avoir_perdu_une_vie) > 1) { // Vérifie si le joueur est sur un piège
        ply.setVies(ply.getVies() - 1);
        temps_apres_avoir_perdu_une_vie = current_time;
    }
    else if (map.isOnObjet(ply.getX(), ply.getY())) { // Vérifie si le joueur est sur un objet
        cout << "Objet récupéré !" << endl;
        map.setSpace(ply.getX(), ply.getY()); // Remplace l'objet par un espace vide
        objetsRecuperes++; // Incrémente le compteur d'objets récupérés
    }

    if (ply.getVies() <= 0) {
        ply.setIsDead(true);
    }

    if (ply.isDeadPlayer()) {
        mapIndex = 6;
        ply.teleportToOppositeDoor(map);
        ply.setIsDead(false);
    }

    if (mapIndex == 2) {
        map.niveau1(start);
    }
    else if (mapIndex == 3) {
        static bool sbireInit = false;

        if (!enemiesInitialized) {
            chevalier = Mob(8,8);
            squelette = Mob(10,12);
            sbireInit = true;
        }

        chevalier.moveAuto(map);
        squelette.moveAuto(map);
        
        // si le boss touche le joueur
        bool estTouche = false;
        estTouche = estTouche || (chevalier.getX() == ply.getX() && chevalier.getY() == ply.getY());
        estTouche = estTouche || (squelette.getX() == ply.getX() && squelette.getY() == ply.getY());
        if (estTouche && (current_time - temps_apres_avoir_perdu_une_vie) > 1) {
            cout << "Vous avez été touché par le boss !" << endl;
            ply.setVies(ply.getVies() - 1);
            temps_apres_avoir_perdu_une_vie = current_time;
        }

        if (objetsRecuperes == 3) {
            map.setDoor(29, 9);
        }
    }
    else if (mapIndex == 4) {
        niveau3(start);
    }
}

void Jeu::niveau3(time_t start) {
    static bool bossInitialized = false; // sinn ça l'init plein 
    //static bool trapOn = false; //ss le static il revient à false à chaque fois

    if (!bossInitialized) {
        setLifeBoss(3); // init la vie du boss une seule fois
        bossInitialized = true;
    }

    Map& activeMap = maps[mapIndex];

    //if (!trapOn){
        activeMap.setTrapNiveau3(start, 5);
      //  trapOn = true;
    //}

    if (activeMap.isOnSkelet(ply.getX(), ply.getY())) {
        cout << "dégats mis" << endl;
        activeMap.setSpace(ply.getX(), ply.getY());

        setLifeBoss(getLifeBoss() - 1);
        cout << "Dégat restant : " << getLifeBoss() << endl;

        if (getLifeBoss() <= 0) {
            cout << "nah, i'd win" << endl;
            switchMap();
            setBossDefeated();
        }
    }

    if (getBossDefeated() && !bossCleared) {
        cerr << "Nettoyage du boss niveau 3" << endl;
        activeMap.ClearBossNiveau3();
        bossCleared = true;
    }
}

void Jeu::switchMap()
{
    if (mapIndex < static_cast<int>(maps.size()) - 1) {  
        mapIndex++;
    }
}

void Jeu::setLifeBoss(int l) {
    boss.setLife(l);
}
int Jeu::getLifeBoss() const {
    return boss.getLife();
}
void Jeu::setBossDefeated() {
    boss.setDefeated(true);
}

bool Jeu::getBossDefeated() const {
    return boss.isDefeated();
}

Player& Jeu::getPly() {
    return ply;
}

Map Jeu::getActive() const
{
    return maps[mapIndex];
}

void Jeu::testRegressionJeu() {
    cout << "----------Début des tests de régression pour Jeu...-----------" << endl;
    Jeu jeu;

    cout<<"Test du constructeur"<<endl;
    assert(jeu.mapIndex == 0);
    assert(jeu.getPly().getX() == 1);
    assert(jeu.getPly().getY() == 9);
    cout<<"Test du constructeur : OK"<<endl;

    cout<<"Test de setQuit et getQuit"<<endl;
    jeu.setQuit(true);
    assert(jeu.quit == true);
    jeu.setQuit(false);
    assert(jeu.quit == false);
    assert(jeu.getQuit() == jeu.quit);
    cout<<"Test de setQuit et getQuit : OK"<<endl;

    cout<<"Test de switchMap"<<endl;
    jeu.switchMap();
    assert(jeu.mapIndex == 1);
    cout<<"Test de switchMap : OK"<<endl;

    cout<<"Test de actionClavier"<<endl;
    jeu.actionClavier('d');
    assert(jeu.getPly().getX() == 2);
    jeu.actionClavier('q');
    assert(jeu.getPly().getX() == 1);
    jeu.actionClavier('z');
    assert(jeu.getPly().getY() == 8);
    jeu.actionClavier('s');
    assert(jeu.getPly().getY() == 9 );

    jeu.actionClavier('x');
    assert(jeu.getQuit() == true);
    cout<<"Test de actionClavier : OK"<<endl;

    cout<<"Test de actionsAutomatiques"<<endl;
    jeu.actionsAutomatiques();
    cout<<"Test de actionsAutomatiques : OK"<<endl;


    cout << "-------------Fin des tests de régression pour Jeu-------------" << endl;
}
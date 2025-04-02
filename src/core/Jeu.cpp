#include "Jeu.h"
#include <iostream>
#include <ctime>
#include "BossIA.h"
using namespace std;

Jeu::Jeu() : ply(), mapIndex(3) {
    for (int i = 1; i <= 7; ++i) { //stocker comme un tableau, 0 est map(1)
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
        // Utilisez l'instance de boss existante au lieu d'en créer une nouvelle
        boss.moveToPlayer(map,getConstPly()); // Le boss poursuit le joueur

        // Vérifie si le boss touche le joueur
        if (boss.getX() == ply.getX() && boss.getY() == ply.getY()) {
            cout << "Le boss vous a attrapé !" << endl;
            ply.setVies(0); // Le joueur est tué
        }

        if (objetsRecuperes == 3) {
            map.setDoor(29, 9);
        }
    }
    else if (mapIndex == 4) {
        map.niveau3(start);
        if (map.isOnDamage(ply.getX(), ply.getY())) {
            cout << "Damage inflicted on the boss!" << endl;
            map.setSpace(ply.getX(), ply.getY());
            map.setcountdamage();
            cout << "Damage count: " << map.getcountdamage() << endl;
            if (map.getcountdamage() >= 1) {
                cout << "You have defeated the boss!" << endl;
                switchMap();
            }
        }
    }
}

void Jeu::switchMap()
{
    if (mapIndex < static_cast<int>(maps.size()) - 1) {  
        mapIndex++;
    }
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
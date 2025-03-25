#include "Jeu.h"
#include <iostream>
#include <ctime>
using namespace std;

Jeu::Jeu() : ply(), mapIndex(0) {
    for (int i = 1; i <= 5; ++i) { //stocker comme un tableau, 0 est map(1)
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
    Map& map = maps[mapIndex]; // Utilisation de la référence pour modifier directement la carte active
    if (temp == false){
        start = time(NULL);
        temp = true;
    }
    if (map.isOnDoor(ply.getX(), ply.getY()))
    {
        ply.teleportToOppositeDoor(map);  // tp aux bonnes coordonnées
        switchMap();  // change la carte
        start = time(NULL);
    }
    if (map.isOnTrap(ply.getX(), ply.getY()))
    {
        mapIndex=4;
        ply.teleportToOppositeDoor(map);

    }
    if (mapIndex == 2){
        if (time(NULL) - start >=2){
            map.niveau1(start);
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
#include "Player.h"
#include <iostream>
#include <cassert>
using namespace std;
#include <iostream>

Player::Player() { x=1; y=9;}

void Player::gauche(const Map &m)
{
	if (m.estPositionPersoValide(x - 1, y))
		x--;
}

void Player::droite(const Map &m)
{
	if (m.estPositionPersoValide(x + 1, y))
		x++;
}

void Player::bas(const Map &m) //c'est un tableau, c'est pour ça que augmenter fais descendre et diminuer fais monter pour y
{
	if (m.estPositionPersoValide(x, y + 1))
		y++;
}

void Player::haut(const Map &m)
{
	if (m.estPositionPersoValide(x, y - 1))
		y--;
}

void Player::teleportToOppositeDoor(const Map &m) {   

    int X = getX();
    int Y = getY();


    //code ne marche plus si y'a des portes en haut/bas
    if(X == 0){
            x = 28;
            y = Y;
        }
        else {
            x = 1;
            y = Y;
        }
}

void Player::testRegressionPlayer() {
    cout << "Début des tests de régression pour Player..." << endl;

    Map m(1); // Supposons que Map soit correctement initialisée
    Player p;

    // Test du constructeur
    assert(p.getX() == 1 && p.getY() == 9);

    // Test déplacement droite
    p.droite(m);
    assert(p.getX() == 2 && p.getY() == 9);

    // Test déplacement gauche
    p.gauche(m);
    assert(p.getX() == 1 && p.getY() == 9); // Impossible d'aller plus à gauche si déjà en bordure

    // Test déplacement bas
    cout << "JHGNVOERVBIUERBVURBVUBR  " << p.getX() << ";" << p.getY() << endl;
    p.bas(m);
    cout << "JHGNVOERVBIUERBVURBVUBR  " << p.getX() << ";" << p.getY() << endl;
    assert(p.getX() == 1 && p.getY() == 10);

    // Test déplacement haut
    p.haut(m);
    assert(p.getX() == 1 && p.getY() == 9);

    // Test téléportation
    p.teleportToOppositeDoor(m);
    assert((p.getX() == 28 || p.getX() == 1) && p.getY() == 9);

    cout << "Test de régression de Player terminé." << endl;
}

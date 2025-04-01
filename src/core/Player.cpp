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

bool Player::isDeadPlayer() const {
    return isDead;
}

int Player::getVies() const {
    return vies;
}

void Player::setVies(int v) {
    vies = v;
}

void Player::setIsDead(bool d) {
    isDead = d;
}

void Player::testRegressionPlayer() {
    cout <<"--------Début des tests de régression pour Player...----------" << endl;

    Map m; // Supposons que Map soit correctement initialisée
    Player p;

    cout<<"Test du constructeur"<<endl;
    assert(p.getX() == 1 && p.getY() == 9);
    cout<<"Test du constructeur : OK"<<endl;

    cout<<"Test déplacement droite"<<endl;
    p.droite(m);
    assert(p.getX() == 2 && p.getY() == 9);
    cout<<"Test déplacement droite : OK"<<endl;

    cout<<"Test déplacement gauche"<<endl;
    p.gauche(m);
    assert(p.getX() == 1 && p.getY() == 9); // Impossible d'aller plus à gauche si déjà en bordure
    cout<<"Test déplacement gauche : OK"<<endl;

    cout<<"Test déplacement bas"<<endl;
    p.bas(m);
    assert(p.getX() == 1 && p.getY() == 10);
    cout<<"Test déplacement bas : OK"<<endl;

    cout<<"Test déplacement haut"<<endl;
    p.haut(m);
    assert(p.getX() == 1 && p.getY() == 9);
    cout<<"Test déplacement haut : OK"<<endl;

    cout<<"Test téléportation"<<endl;
    p.teleportToOppositeDoor(m);
    assert((p.getX() == 28 || p.getX() == 1) && p.getY() == 9);
    cout<<"Test téléportation : OK"<<endl;

    cout <<"------------Test de régression de Player terminé--------------" << endl;
}

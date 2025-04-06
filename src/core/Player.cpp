#include "Player.h"
#include <iostream>
#include <cassert>
using namespace std;
#include <iostream>

Player::Player() { x=1; y=9;}

void Player::left(const Map &m)
{
	if (m.isPlayerPositionValid(x - 1, y))
		x--;
}

void Player::right(const Map &m)
{
	if (m.isPlayerPositionValid(x + 1, y))
		x++;
}

void Player::down(const Map &m) //c'est un tableau, c'est pour ça que augmenter fais descendre et diminuer fais monter pour y
{
	if (m.isPlayerPositionValid(x, y + 1))
		y++;
}

void Player::up(const Map &m)
{
	if (m.isPlayerPositionValid(x, y - 1))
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

int Player::getLives() const {
    return lives;
}

void Player::setLives(int v) {
    lives = v;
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
    p.right(m);
    assert(p.getX() == 2 && p.getY() == 9);
    cout<<"Test déplacement droite : OK"<<endl;

    cout<<"Test déplacement gauche"<<endl;
    p.left(m);
    assert(p.getX() == 1 && p.getY() == 9); // Impossible d'aller plus à gauche si déjà en bordure
    cout<<"Test déplacement gauche : OK"<<endl;

    cout<<"Test déplacement bas"<<endl;
    p.down(m);
    assert(p.getX() == 1 && p.getY() == 10);
    cout<<"Test déplacement bas : OK"<<endl;

    cout<<"Test déplacement haut"<<endl;
    p.up(m);
    assert(p.getX() == 1 && p.getY() == 9);
    cout<<"Test déplacement haut : OK"<<endl;

    cout<<"Test téléportation"<<endl;
    p.teleportToOppositeDoor(m);
    assert((p.getX() == 28 || p.getX() == 1) && p.getY() == 9);
    cout<<"Test téléportation : OK"<<endl;

    cout <<"------------Test de régression de Player terminé--------------" << endl;
}

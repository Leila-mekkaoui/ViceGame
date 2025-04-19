#include "Player.h"
#include <iostream>
#include <cassert>
using namespace std;
#include <iostream>

Player::Player() { reset();}

void Player::reset(){
    x=1; 
    y=9;
    lives = 3;
    isDead = false;
}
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

void Player::teleportToOppositeDoor() {   

    int X = getX();
    int Y = getY();

    
    if(Y == 0){
            x = X;
            y = 19;
        }
    else {
            x = 1;
            y = Y;
        }
}

void Player::setX(int nx){
    x = nx;
}

void Player::setY(int ny){
    y = ny;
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

void Player::increaseLife(){
    if (lives < 3)
    lives ++;
}

void Player::decreaseLife(){
    lives --;
}

void Player::setIsDead(bool d) {
    isDead = d;
}

//---------------------TEST DE REGRESSION-----------------------

void Player::testRegressionPlayer() {
    cout <<"--------Début des tests de régression pour Player...----------" << endl;

    Map m;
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
    assert(p.getX() == 1 && p.getY() == 9);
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
    p.teleportToOppositeDoor();
    assert((p.getX() == 28 || p.getX() == 1) && p.getY() == 9);
    cout<<"Test téléportation : OK"<<endl;

    cout <<"------------Test de régression de Player terminé--------------" << endl;
}

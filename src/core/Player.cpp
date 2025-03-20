#include "Player.h"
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

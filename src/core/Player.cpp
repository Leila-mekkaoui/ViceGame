#include "Player.h"
#include <iostream>

Player::Player() { x=1; y=1;}

/*void Player::move(char direction) {
    if (direction == 'z') y--;
    if (direction == 's') y++;
    if (direction == 'q') x--;
    if (direction == 'd') x++;
}

void Player::render() const {
    std::cout << "Player at position (" << x << ", " << y << ")\n";
}
*/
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
    //std::cout << "DEBUG: Entrée dans teleportToOppositeDoor()" << std::endl;
//si la carte utilisais tout l'espace du tableau (elle fais que 19 de large, on aurait pris dimX et dimY pour chercher la porte)
    int X = getX();
    int Y = getY();

    //std::cout << "DEBUG: Avant calcul - tX=" << tX << " tY=" << tY << " DX=" << DX << " DY=" << DY << std::endl;

    if(m.identifiant == 1 || m.identifiant ==2){ // faut d'abord regarder l'identifiant de la map dans laquelle on est puis on teste toutes les portes de chaque map
        if(X == 0){
            x = 32;
            y = Y;
        }
        else {
            x = 1;
            y = Y;
        }
    }

    // if (X == 0) {
    //     x = 17; y = Y;
    // } else if (X == 18) {
    //     x = 1; y = Y;
    // } else if (Y == 0) {
    //     x = X; y = 13;
    // } else {
    //     x = X; y = 1;
    // }

    //std::cout << "DEBUG: Après calcul - x=" << x << " y=" << y << std::endl;
}

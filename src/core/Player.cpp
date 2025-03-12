#include "Player.h"
#include <iostream>

Player::Player() { x=1; y=1;}

/*void Player::move(char direction) {
    // Déplacer le joueur en fonction de la direction
    if (direction == 'w') y--;
    if (direction == 's') y++;
    if (direction == 'a') x--;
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

void Player::bas(const Map &m) //c'est un tableau, c'est pour ça que augmenter fais descendre et diminuer fais monter
{
	if (m.estPositionPersoValide(x, y + 1))
		y++;
}

void Player::haut(const Map &m)
{
	if (m.estPositionPersoValide(x, y - 1))
		y--;
}





#include "Player.h"
#include <iostream>

Player::Player() : x(0), y(0) {}

void Player::move(char direction) {
    // Déplacer le joueur en fonction de la direction
    if (direction == 'w') y--;
    if (direction == 's') y++;
    if (direction == 'a') x--;
    if (direction == 'd') x++;
}

void Player::render() const {
    std::cout << "Player at position (" << x << ", " << y << ")\n";
}




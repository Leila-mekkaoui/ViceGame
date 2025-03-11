#include "Player.h"
#include <iostream>

Player::Player() : x(1), y(1) {}  // Initialisation de la position

int Player::getX() const { return x; }
int Player::getY() const { return y; }

void Player::moveLeft(Map& map) {
    if (map.isWalkable(x - 1, y)) {
        x -= 1;
    }
}

void Player::moveRight(Map& map) {
    if (map.isWalkable(x + 1, y)) {
        x += 1;
    }
}

void Player::moveUp(Map& map) {
    if (map.isWalkable(x, y - 1)) {
        y -= 1;
    }
}

void Player::moveDown(Map& map) {
    if (map.isWalkable(x, y + 1)) {
        y += 1;
    }
}

void Player::printPosition() const {
    std::cout << "Player position: (" << x << ", " << y << ")" << std::endl;
}

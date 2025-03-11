#include "Player.h"

Player::Player()
{
    position.x = 1;  // Initial position on X
    position.y = 1;  // Initial position on Y
    position.w = 1;  // Size of the player (assuming it's 1x1 for simplicity)
    position.h = 1;
}

void Player::moveLeft(const Terrain &ter)
{
    if (ter.getXYasChar(position.x - 1, position.y) != '#')
        position.x -= 1;
}

void Player::moveRight(const Terrain &ter)
{
    if (ter.getXYasChar(position.x + 1, position.y) != '#')
        position.x += 1;
}

void Player::moveUp(const Terrain &ter)
{
    if (ter.getXYasChar(position.x, position.y - 1) != '#')
        position.y -= 1;
}

void Player::moveDown(const Terrain &ter)
{
    if (ter.getXYasChar(position.x, position.y + 1) != '#')
        position.y += 1;
}



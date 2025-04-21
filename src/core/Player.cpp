#include "Player.h"
#include <iostream>
#include <cassert>
using namespace std;
#include <iostream>

Player::Player() { reset();}

// réinitialisation du joueur
void Player::reset(){
    // coordonnées
    x=1; 
    y=9;
    // vies
    lives = 3;
    // état de mort
    isDead = false;
}

// déplacement à gauche
void Player::left(const Map &m)
{
    // si la position est valide
	if (m.isPlayerPositionValid(x - 1, y))
		x--;
}

// déplacement à droite
void Player::right(const Map &m)
{
    // si la position est valide
	if (m.isPlayerPositionValid(x + 1, y))
		x++;
}

// déplacement vers le bas
void Player::down(const Map &m) //c'est un tableau, c'est pour ça que augmenter fais descendre et diminuer fais monter pour y
{
    // si la position est valide
	if (m.isPlayerPositionValid(x, y + 1))
		y++;
}

// déplacement vers le haut
void Player::up(const Map &m)
{
    // si la position est valide
	if (m.isPlayerPositionValid(x, y - 1))
		y--;
}

// téléportation à la porte opposée
void Player::teleportToOppositeDoor() {   
    // coordonnées
    int X = getX();
    int Y = getY();

    // Si la porte est en haut    
    if(Y == 0){
            x = X;
            y = 19;
        }
    // Si la porte est à droite
    else {
            x = 1;
            y = Y;
        }
}

// définition des coordonnées
void Player::setX(int nx){
    x = nx;
}
void Player::setY(int ny){
    y = ny;
}

// vérification si le joueur est mort
bool Player::isDeadPlayer() const {
    return isDead;
}

// obtention du nombre de vies
int Player::getLives() const {
    return lives;
}

// définition du nombre de vies
void Player::setLives(int v) {
    lives = v;
}

// augmentation du nombre de vies
void Player::increaseLife(){
    // si le nombre de vies n'est pas à 3
    if (lives < 3)
    lives ++;
}

// diminution du nombre de vies
void Player::decreaseLife(){
    lives --;
}

// définition de l'état de mort
void Player::setIsDead(bool d) {
    isDead = d;
}

//---------------------TEST DE REGRESSION-----------------------

void Player::testRegressionPlayer() {
    cout << "---------- Début des tests de régression pour Player ----------" << endl;
    
    // Test 1: Constructeur et initialisation
    cout << "Test 1: Constructeur et initialisation..." << endl;
    Player p;
    assert(p.getX() == 1 && p.getY() == 9);
    assert(p.getLives() == 3);
    assert(!p.isDeadPlayer());
    cout << "Test 1 réussi" << endl;

    // Test 2: Déplacements
    cout << "Test 2: Déplacements..." << endl;
    Map m;
    
    // Test déplacement droite
    p.right(m);
    assert(p.getX() == 2 && p.getY() == 9);
    
    // Test déplacement gauche
    p.left(m);
    assert(p.getX() == 1 && p.getY() == 9);
    
    // Test déplacement bas
    p.down(m);
    assert(p.getX() == 1 && p.getY() == 10);
    
    // Test déplacement haut
    p.up(m);
    assert(p.getX() == 1 && p.getY() == 9);
    cout << "Test 2 réussi" << endl;

    // Test 3: Gestion des vies
    cout << "Test 3: Gestion des vies..." << endl;
    p.setLives(2);
    assert(p.getLives() == 2);
    
    p.increaseLife();
    assert(p.getLives() == 3);
    
    p.decreaseLife();
    assert(p.getLives() == 2);
    cout << "Test 3 réussi" << endl;

    // Test 4: État de mort
    cout << "Test 4: État de mort..." << endl;
    p.setIsDead(true);
    assert(p.isDeadPlayer());
    
    p.setIsDead(false);
    assert(!p.isDeadPlayer());
    cout << "Test 4 réussi" << endl;

    // Test 5: Téléportation
    cout << "Test 5: Téléportation..." << endl;
    p.teleportToOppositeDoor();
    assert((p.getX() == 28 || p.getX() == 1) && p.getY() == 9);
    cout << "Test 5 réussi" << endl;

    // Test 6: Reset
    cout << "Test 6: Reset..." << endl;
    p.reset();
    assert(p.getX() == 1 && p.getY() == 9);
    assert(p.getLives() == 3);
    assert(!p.isDeadPlayer());
    cout << "Test 6 réussi" << endl;

    cout << "---------- Tous les tests de régression ont réussi ----------" << endl;
}

#include "Jeu.h"

Jeu::Jeu() : ply(), mapIndex(0) {
    for (int i = 1; i <= 5; ++i) { //stocker comme un tableau, 0 est map(1)
        maps.emplace_back(i);
    }
}

bool Jeu::actionClavier(const char touche)
{
    Map& activeMap = maps[mapIndex];  // Récupérer la carte active

    switch (touche) // zqsd pour se déplacer, x pour quitter
    {
    case 'q':
        ply.gauche(activeMap);
        
        break;
    case 'd':
        ply.droite(activeMap);
        
        break;
    case 'z':
        ply.haut(activeMap);
        break;
    case 's':
        ply.bas(activeMap);
        break;
    case 'x':
        quit = true;
    }
    return true;
}

void Jeu::actionsAutomatiques()
{
    if (getActive().isOnDoor(ply.getX(), ply.getY(), getActive()))
        {
            getPly().teleportToOppositeDoor(getActive());  // tp aux bonnes coordonnées
            switchMap();  // change la carte
        }
    if (getActive().isOnTrap(ply.getX(), ply.getY(), getActive()))
    {
        quit = true; //temporaire
    }

}

void Jeu::switchMap()
{
    if (mapIndex < static_cast<int>(maps.size()) - 1) {  
        mapIndex++;
    }
}


Player& Jeu::getPly() {
    return ply;
}

const Map& Jeu::getActive() const
{
    return maps[mapIndex];
}

void Jeu::testRegression() {

    Jeu jeu;

    // Test initial map index
    assert(jeu.mapIndex == 0);

    // Test initial player position
    assert(jeu.getPly().getX() == 0);
    assert(jeu.getPly().getY() == 0);

    // Test switching maps
    jeu.switchMap();
    assert(jeu.mapIndex == 1);

    // Test player movement
    jeu.actionClavier('d');
    assert(jeu.getPly().getX() == 1);
    jeu.actionClavier('q');
    assert(jeu.getPly().getX() == 0);
    jeu.actionClavier('z');
    assert(jeu.getPly().getY() == 1);
    jeu.actionClavier('s');
    assert(jeu.getPly().getY() == 0);

    // Test quitting the game
    jeu.actionClavier('x');
    assert(jeu.quit == true);

    // Test automatic actions
    jeu.actionsAutomatiques();
    // Add specific assertions based on the expected behavior of actionsAutomatiques
}
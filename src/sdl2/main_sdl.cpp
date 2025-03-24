#include <iostream>
#include "SDLJeu.h"

using namespace std;

int main(int argc, char* argv[])
{
    // Créer une instance de SDLJeu
    SDLJeu sdlJeu;

    // Boucle principale du jeu
    sdlJeu.sdlBoucle();

    return 0;
}


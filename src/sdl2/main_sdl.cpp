#include "SDLGame.h"

int main(int argc, char **argv)
{
	// Création du jeu
	SDLGame sj;

	// Boucle principale du jeu
	sj.sdlLoop();

	// Retour du programme
	return 0;
}

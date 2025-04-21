#include "winTxt.h"
#include "txtGame.h"

int main(int argc, char **argv)
{
	// Nettoyage de la console si pas fait avant
	termClear();

	// Création du jeu
	Game game;

	// Boucle principale du jeu
	txtLoop(game);

	// Nettoyage de la console
	termClear();
	return 0;
}

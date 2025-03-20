#include "winTxt.h"
#include "txtJeu.h"

int mainTxt(int argc, char **argv)
{
	termClear();
	Jeu jeu;
	txtBoucle(jeu);
	termClear();
	return 0;
}

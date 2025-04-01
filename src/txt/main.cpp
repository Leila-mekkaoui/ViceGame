#include "winTxt.h"
#include "txtJeu.h"

int main(int argc, char **argv)
{
	termClear();
	Jeu game;
	txtLoop(game);
	termClear();
	return 0;
}

#include "winTxt.h"
#include "txtGame.h"

int main(int argc, char **argv)
{
	termClear();
	Jeu game;
	txtLoop(game);
	termClear();
	return 0;
}

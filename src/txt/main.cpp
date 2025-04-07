#include "winTxt.h"
#include "txtGame.h"

int main(int argc, char **argv)
{
	termClear();
	Game game;
	txtLoop(game);
	termClear();
	return 0;
}

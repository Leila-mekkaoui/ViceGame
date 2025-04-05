#include "SDLJeu.h"

int main(int argc, char **argv)
{
	srand(time(NULL));
	SDLJeu sj;
	sj.sdlLoop();
	return 0;
}

#include "winTxt.h"
#include "txtJeu.h"


int main(int argc, char **argv)
{
    termClear();
    Jeu jeu;
    txtBoucle(jeu);  // Commence la boucle de jeu
    termClear();
    return 0;
}


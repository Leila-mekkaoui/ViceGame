#ifndef _SDLJEU_H
#define _SDLJEU_H

#include <SDL.h>
#include <SDL_ttf.h>
#include <SDL_image.h>


#include "Jeu.h"


/**
    La classe gérant le jeu avec un affichage SDL
*/
class SDLJeu
{
private:
    Jeu jeu;

    SDL_Window *window;
    SDL_Renderer *renderer;

    SDLSprite im_player;

public:
    SDLJeu();
    ~SDLJeu();
    void sdlBoucle();
    void sdlAff();
};

#endif


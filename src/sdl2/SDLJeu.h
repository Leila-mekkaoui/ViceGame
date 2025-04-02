#ifndef _SDLJEU_H
#define _SDLJEU_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>

#include <set>
#include <map>
#include <vector>

#include "../core/Jeu.h"
#include "SDLSprite.h"

/**
    La classe gerant le jeu avec un affichage SDL
*/
class SDLJeu
{

private:
    Jeu jeu;

    SDL_Window *window;
    SDL_Renderer *renderer;
    TTF_Font *font;

    SDLSprite font_im;
    SDL_Color font_color;

    Mix_Chunk *sound;
    bool withSound;

    SDLSprite im_player;
    SDLSprite im_background;
    SDLSprite im_trap;
    SDLSprite im_warning;
    SDLSprite im_damage;
    SDLSprite im_door;
    SDLSprite im_miror;
    SDLSprite im_piece;
    SDLSprite im_vin;
    SDLSprite im_boss; // Sprite for the boss

    int bossX, bossY; // Position of the boss
    int bossDirX, bossDirY; // Direction of the boss's movement

    std::set<std::pair<int, int>> collectedObjects;
    std::map<std::pair<int, int>, int> objectTypes;  

    bool souris;
    bool touche;

public:
    SDLJeu();
    ~SDLJeu();
    void sdlLoop();
    void sdlAff();
    static void testRegressionJeuSDL(); 
};

#endif
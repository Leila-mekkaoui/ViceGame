#ifndef _SDLJEU_H
#define _SDLJEU_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>

#include <set>
#include <map>
#include <vector>

#include "../core/Game.h"
#include "SDLSprite.h"

/**
    La classe gerant le jeu avec un affichage SDL
*/
class SDLGame
{

private:
    Game jeu;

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
    SDLSprite im_crane;
    SDLSprite im_crane_r;
    SDLSprite im_door;
    SDLSprite im_miror;
    SDLSprite im_piece;
    SDLSprite im_vin;

    SDLSprite im_boss;
    SDLSprite im_panda;
    
    SDLSprite im_knight;
    SDLSprite im_skeleton;
    SDLSprite im_monster;
    SDLSprite im_monsterFinal1;
    SDLSprite im_monsterFinal2;
    SDLSprite im_monsterFinal3;
    SDLSprite im_guideb;
    SDLSprite im_guidem;

    SDLSprite im_heartp; 
    SDLSprite im_heartd; 
    SDLSprite im_heartb;

    SDLSprite im_arbalet;
    SDLSprite im_arch;
    SDLSprite im_cavalier;
    SDLSprite im_farmer;

    bool animationLoaded_credits = false;
    bool animationLoaded_idle_panda = false;
    SDLSprite creditSprite;
    SDLSprite idle_pandaSprite;

    std::set<std::pair<int, int>> collectedObjects;
    std::map<std::pair<int, int>, int> objectTypes;  

    std::map<std::pair<int, int>, int> villagerTypes;
    

    // bool mouse;
    // bool key;

public:
    SDLGame();
    ~SDLGame();
    void cleanSprites();
    void sdlLoop();
    void sdlDisplay();
    void sdlMenu(); 
    static void testRegressionJeuSDL();
};

#endif
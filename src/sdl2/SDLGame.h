#ifndef _SDLGAME_H
#define _SDLGAME_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_main.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>

#include <set>
#include <map>
#include <vector>

#include "../core/Game.h"
#include "SDLSprite.h"


/**
 * @class SDLGame
 * @brief La classe gerant le jeu avec un affichage SDL
 */
class SDLGame
{

private:
    Game jeu; /** @brief jeu*/

    SDL_Window *window; /** @brief fenêtre*/
    SDL_Renderer *renderer; /** @brief renderer*/
    TTF_Font *font; /** @brief police d'écriture*/

    SDLSprite font_im; /** @brief Sprite de la police*/
    SDL_Color font_color; /** @brief couleur*/

    Mix_Chunk *sound; /** @brief son*/
    bool withSound; /** @brief booléen pour le son*/

    SDLSprite im_player; /** @brief joueur*/
    SDLSprite im_background; /** @brief fond*/

    SDLSprite im_trap; /** @brief piège*/
    SDLSprite im_warning; /** @brief avertissement de piège*/
    SDLSprite im_crane; /** @brief crane*/
    SDLSprite im_crane_r; /** @brief crane rouge*/
    SDLSprite im_door; /** @brief porte*/
    SDLSprite im_miror; /** @brief miroir*/
    SDLSprite im_piece; /** @brief pièce*/
    SDLSprite im_vin; /** @brief vin*/

    SDLSprite im_boss; /** @brief boss*/
    SDLSprite im_panda; /** @brief panda*/
    
    SDLSprite im_knight; /** @brief chevalier*/
    SDLSprite im_skeleton; /** @brief squelette*/
    SDLSprite im_monster; /** @brief monstre*/
    SDLSprite im_monsterFinal1; /** @brief monstre final 1*/
    SDLSprite im_monsterFinal2; /** @brief monstre final 2*/
    SDLSprite im_monsterFinal3; /** @brief monstre final 3*/
    SDLSprite im_guideb; /** @brief guide normal*/
    SDLSprite im_guidem; /** @brief guide méchant*/

    SDLSprite im_heartp; /** @brief coeur joueur*/
    SDLSprite im_heartd; /** @brief coeur manquant*/
    SDLSprite im_heartb; /** @brief coeur boss*/

    SDLSprite im_arbalet; /** @brief arbalètier*/
    SDLSprite im_arch; /** @brief archer*/
    SDLSprite im_cavalier; /** @brief cavalier*/
    SDLSprite im_farmer; /** @brief fermier*/

    bool animationsLoaded = false; /** @brief animations chargées*/
    bool animationCreditsFinished = false; /** @brief animation des crédits terminée*/
    SDLSprite creditSprite; /** @brief sprite des crédits*/
    SDLSprite idle_pandaSprite; /** @brief sprite du panda*/

    set<pair<int, int>> collectedObjects; /** @brief objets collectés*/
    map<pair<int, int>, int> objectSelections; /** @brief types d'objets*/
    map<pair<int, int>, int> villagerSelections; /** @brief types de villageois*/


public:
    /**
     * @brief Constructeur de la classe SDLGame.
     */
    SDLGame();
    /**
     * @brief Destructeur de la classe SDLGame.
     */
    ~SDLGame();
    /**
     * @brief Nettoyage des sprites.
     */
    void cleanSprites();
    /**
     * @brief Boucle principale du jeu.
     */
    void sdlLoop();
    /**
     * @brief Affichage du jeu.
     */
    void sdlDisplay();
    /**
     * @brief Menu du jeu.
     */
    void sdlMenu(); 
    /**
     * @brief Test de régression du jeu.
     */
    static void testRegressionJeuSDL();
};

#endif
#ifndef _SDLJEU_H
#define _SDLJEU_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>


#include "../core/Jeu.h"
#include "SDLSprite.h"


/**
    La classe gérant le jeu avec un affichage SDL
*/
class SDLJeu
{
public:
    // Constructeur et destructeur
    SDLJeu(int width, int height);
    ~SDLJeu();

    // Initialisation de SDL et des ressources
    void init();

    // Chargement des textures à partir d'un fichier
    SDL_Texture *loadTexture(const char *filePath);

    // Rendu de l'affichage du jeu
    void render(const Jeu &jeu);

    // Gestion des événements (clavier, fenêtre, etc.)
    void handleEvents(Jeu &jeu);

private:
    SDL_Window *window;
    SDL_Renderer *renderer;

    // Dessin de la carte
    void drawMap(const Map &map);

    // Dessin du joueur
    void drawPlayer(const Player &ply);

    // Libération des ressources SDL
    void cleanUp();
};


#endif


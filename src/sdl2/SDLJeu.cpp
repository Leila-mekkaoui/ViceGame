#include "SDLGraphics.h"
#include <iostream>

SDLJeu::SDLJeu(int width, int height)
    : window(nullptr), renderer(nullptr)
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        std::cerr << "Erreur SDL: " << SDL_GetError() << std::endl;
    }

    if (IMG_Init(IMG_INIT_PNG) == 0)
    {
        std::cerr << "Erreur SDL_image: " << IMG_GetError() << std::endl;
        SDL_Quit();
    }

    window = SDL_CreateWindow("Jeu SDL", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, width, height, SDL_WINDOW_SHOWN);
    if (!window)
    {
        std::cerr << "Erreur de création de fenêtre: " << SDL_GetError() << std::endl;
        SDL_Quit();
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer)
    {
        std::cerr << "Erreur de création de renderer: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
    }
}

SDLJeu::~SDLJeu()
{
    cleanUp();
}

void SDLJeu::init()
{
    // Initialisation de SDL et des ressources nécessaires
}

SDL_Texture *SDLJeu::loadTexture(const char *filePath)
{
    SDL_Texture *texture = IMG_LoadTexture(renderer, filePath);
    if (!texture)
    {
        std::cerr << "Erreur de chargement de texture: " << IMG_GetError() << std::endl;
    }
    return texture;
}

void SDLJeu::render(const Jeu &jeu)
{
    // Effacer l'écran
    SDL_RenderClear(renderer);

    // Récupérer la carte active et le joueur
    const Map &map = jeu.getActive();
    const Player &ply = jeu.getConstPly();

    // Affichage de la carte
    drawMap(map);

    // Affichage du joueur
    drawPlayer(ply);

    // Mettre à jour l'écran
    SDL_RenderPresent(renderer);
}

void SDLJeu::drawMap(const Map &map)
{
    SDL_Texture *mapTexture = loadTexture("../assets/Map1.png");
    SDL_Rect mapRect = {0, 0, 800, 600}; // Ajustez la taille de la carte selon vos préférences
    SDL_RenderCopy(renderer, mapTexture, NULL, &mapRect);
    SDL_DestroyTexture(mapTexture);
}

void SDLJeu::drawPlayer(const Player &ply)
{
    SDL_Texture *playerTexture = loadTexture("../assets/player.png");
    SDL_Rect playerRect = {ply.getX() * 32, ply.getY() * 32, 32, 32}; // 32x32 pixels pour le joueur
    SDL_RenderCopy(renderer, playerTexture, NULL, &playerRect);
    SDL_DestroyTexture(playerTexture);
}

void SDLJeu::handleEvents(Jeu &jeu)
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_QUIT)
        {
            jeu.setQuit(true);
        }
        if (event.type == SDL_KEYDOWN)
        {
            switch (event.key.keysym.sym)
            {
            case SDLK_q:
                jeu.actionClavier('q');
                break;
            case SDLK_d:
                jeu.actionClavier('d');
                break;
            case SDLK_z:
                jeu.actionClavier('z');
                break;
            case SDLK_s:
                jeu.actionClavier('s');
                break;
            case SDLK_x:
                jeu.actionClavier('x');
                break;
            case SDLK_r:
                jeu.actionClavier('r');
                break;
            }
        }
    }
}

void SDLJeu::cleanUp()
{
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

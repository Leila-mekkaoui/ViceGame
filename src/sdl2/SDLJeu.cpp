#include <cassert>
#include <iostream>
#include "SDLJeu.h"

using namespace std;

const int TAILLE_SPRITE = 32;  // Taille du sprite

// ============= CLASS SDLJEU =============== //

SDLJeu::SDLJeu() : jeu()
{
    // Initialisation de la SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        cout << "Erreur lors de l'initialisation de la SDL : " << SDL_GetError() << endl;
        SDL_Quit();
        exit(1);
    }

    int imgFlags = IMG_INIT_PNG | IMG_INIT_JPG;
    if (!(IMG_Init(imgFlags) & imgFlags))
    {
        cout << "SDL_image could not initialize! SDL_image Error: " << IMG_GetError() << endl;
        SDL_Quit();
        exit(1);
    }

    int dimx, dimy;
    dimx = jeu.getActive().getDimX();  // Taille de la carte
    dimy = jeu.getActive().getDimY();
    dimx = dimx * TAILLE_SPRITE;
    dimy = dimy * TAILLE_SPRITE;

    // Création de la fenêtre SDL
    window = SDL_CreateWindow("Pacman", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, dimx, dimy, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (window == nullptr)
    {
        cout << "Erreur lors de la création de la fenêtre : " << SDL_GetError() << endl;
        SDL_Quit();
        exit(1);
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // Chargement du sprite du joueur
    im_player.loadFromFile("assets/player.png", renderer);  // Charger le sprite du joueur (player.png)
}

SDLJeu::~SDLJeu()
{
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void SDLJeu::sdlAff()
{
    // Remplir l'écran avec un fond noir
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    int x, y;
    const Map &map = jeu.getActive();
    const Player &ply = jeu.getPly();

    // Charger l'image de fond pour la carte actuelle
    string mapBackgroundFile = "assets/map" + to_string(jeu.getActive().getMapIndex() + 1) + ".png";  // map1.png, map2.png, etc.
    SDLSprite background;
    background.loadFromFile(mapBackgroundFile, renderer);

    // Afficher l'image de fond
    background.draw(renderer, 0, 0, map.getDimX() * TAILLE_SPRITE, map.getDimY() * TAILLE_SPRITE);

    // Afficher le sprite du joueur (Pacman ici)
    im_player.draw(renderer, ply.getX() * TAILLE_SPRITE, ply.getY() * TAILLE_SPRITE, TAILLE_SPRITE, TAILLE_SPRITE);

    // Actualiser le rendu
    SDL_RenderPresent(renderer);
}

void SDLJeu::sdlBoucle()
{
    SDL_Event events;
    bool quit = false;

    // Boucle principale du jeu
    while (!quit)
    {
        // Traitement des événements (mouvement du joueur)
        while (SDL_PollEvent(&events))
        {
            if (events.type == SDL_QUIT)
                quit = true; // Si l'utilisateur ferme la fenêtre
            else if (events.type == SDL_KEYDOWN)
            {
                bool validMove = false;
                switch (events.key.keysym.scancode)
                {
                case SDL_SCANCODE_Z:  // Haut
                    validMove = jeu.actionClavier('z');
                    break;
                case SDL_SCANCODE_S:  // Bas
                    validMove = jeu.actionClavier('s');
                    break;
                case SDL_SCANCODE_Q:  // Gauche
                    validMove = jeu.actionClavier('q');
                    break;
                case SDL_SCANCODE_D:  // Droite
                    validMove = jeu.actionClavier('d');
                    break;
                case SDL_SCANCODE_ESCAPE:
                case SDL_SCANCODE_X:  // Quitter
                    quit = true;
                    break;
                }
            }
        }

        // Affichage du jeu
        sdlAff();
    }
}


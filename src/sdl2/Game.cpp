#include "Game.h"
#include <iostream>

Game::Game() : window(nullptr), renderer(nullptr), mapTexture(nullptr), playerTexture(nullptr),
               running(false) {}

Game::~Game() {
    clean();
}

bool Game::init() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cout << "SDL Initialization failed! SDL_Error: " << SDL_GetError() << std::endl;
        return false;
    }

    window = SDL_CreateWindow("Vice", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 640, 480, SDL_WINDOW_RESIZABLE);
    if (!window) {
        std::cout << "Window creation failed! SDL_Error: " << SDL_GetError() << std::endl;
        return false;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        std::cout << "Renderer creation failed! SDL_Error: " << SDL_GetError() << std::endl;
        return false;
    }

    currentMap = "map1";
    loadMap(currentMap);

    SDL_Surface* tempSurface = IMG_Load("assets/player.png");
    if (!tempSurface) {
        std::cout << "Erreur de chargement du joueur! SDL_Error: " << IMG_GetError() << std::endl;
        return false;
    }
    playerTexture = SDL_CreateTextureFromSurface(renderer, tempSurface);
    SDL_FreeSurface(tempSurface);

    playerPos = {50, 250, 32, 32};

    running = true;
    return true;
}

void Game::loadMap(const std::string& mapName) {
    currentMap = mapName;
    std::string path = "assets/" + mapName + ".png";

    SDL_DestroyTexture(mapTexture);
    SDL_Surface* tempSurface = IMG_Load(path.c_str());
    if (!tempSurface) {
        std::cout << "Erreur de chargement de la map: " << mapName << " SDL_Error: " << IMG_GetError() << std::endl;
        return;
    }
    mapTexture = SDL_CreateTextureFromSurface(renderer, tempSurface);
    SDL_FreeSurface(tempSurface);

    mapBounds = {0, 0, 640, 480};

    std::cout << "Changement de map: " << currentMap << std::endl;
}

void Game::handleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            running = false;
        }
    }
}

void Game::update() {
    const Uint8* keys = SDL_GetKeyboardState(NULL);
    int speed = 2;

    SDL_Rect newPos = playerPos;

    if (keys[SDL_SCANCODE_LEFT]) newPos.x -= speed;
    if (keys[SDL_SCANCODE_RIGHT]) newPos.x += speed;
    if (keys[SDL_SCANCODE_UP]) newPos.y -= speed;
    if (keys[SDL_SCANCODE_DOWN]) newPos.y += speed;

    if (newPos.y < 0) newPos.y = 0;
    if (newPos.y + newPos.h > 480) newPos.y = 480 - newPos.h;

    // Passage à la map suivante
    if (newPos.x + newPos.w >= 640) {
        if (currentMap == "map1") {
            loadMap("map2");
            playerPos.x = 5;  // Réapparition tout à gauche de la map 2
        } else if (currentMap == "map2") {
            loadMap("map3");
            playerPos.x = 5;  // Réapparition tout à gauche de la map 3
        }
        return;
    }

    // Passage à la map précédente
    if (newPos.x <= 0) {
        if (currentMap == "map2") {
            loadMap("map1");
            playerPos.x = 640 - playerPos.w - 5;  // Réapparition tout à droite de la map 1
        } else if (currentMap == "map3") {
            loadMap("map2");
            playerPos.x = 640 - playerPos.w - 5;  // Réapparition tout à droite de la map 2
        }
        return;
    }

    playerPos = newPos;
}


void Game::render() {
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, mapTexture, NULL, NULL);
    SDL_RenderCopy(renderer, playerTexture, NULL, &playerPos);
    SDL_RenderPresent(renderer);
}

void Game::clean() {
    SDL_DestroyTexture(mapTexture);
    SDL_DestroyTexture(playerTexture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

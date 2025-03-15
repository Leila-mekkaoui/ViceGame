#include "Map.h"

Map::Map() : mapTexture(nullptr) {}

Map::~Map() {
    if (mapTexture) {
        SDL_DestroyTexture(mapTexture);
        mapTexture = nullptr;
    }
}

void Map::loadMap(const char* path) {
    // Charger la map depuis un fichier
}

void Map::render(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
    SDL_RenderClear(renderer);
}

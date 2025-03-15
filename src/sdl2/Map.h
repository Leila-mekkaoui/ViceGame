#ifndef MAP_H
#define MAP_H
#include <SDL2/SDL.h>
//
#include <iostream>
#include <vector>



using namespace std;
//

class Map {
public:
    Map();
    ~Map(); // Ajout du destructeur
    void loadMap(const char* path);
    void render(SDL_Renderer* renderer);

private:
    SDL_Texture* mapTexture; // Ajout de la texture de la map
};

#endif
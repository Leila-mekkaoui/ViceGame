#ifndef GAME_H
#define GAME_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <string>

class Game {
public:
    Game();
    ~Game();

    bool init();
    void handleEvents();
    void update();
    void render();
    void clean();
    void loadMap(const std::string& mapName);

    bool isRunning() const { return running; }

private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* mapTexture;
    SDL_Texture* playerTexture;
    SDL_Rect playerPos;
    SDL_Rect mapBounds; // 🔹 Ajoute ça ici
    std::string currentMap;
    bool running;
};

#endif


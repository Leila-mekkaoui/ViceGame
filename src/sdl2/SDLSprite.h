#ifndef _IMAGE_H
#define _IMAGE_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>

#include <vector>
#include <string>
#include <dirent.h> 
#include <sys/types.h>  

//! \brief Pour gérer une image avec SDL2
class SDLSprite
{
private:
    SDL_Surface *m_surface;
    SDL_Texture *m_texture;
    bool m_hasChanged;

    std::vector<SDL_Texture*> animationFrames;
    size_t currentFrame;
    Uint32 lastFrameTime = 0;
    const Uint32 frameDelay = 100; // Délai entre les frames en millisecondes

    bool searchFileInDirectory(const std::string &dirPath, const std::string &filename, std::string &fullPath);

public:
    SDLSprite();
    ~SDLSprite();
    SDLSprite(const SDLSprite &im);
    SDLSprite &operator=(const SDLSprite &im);

    void loadFromFile(const char *filename, SDL_Renderer *renderer);
    void loadFromCurrentSurface(SDL_Renderer *renderer);
    void draw(SDL_Renderer *renderer, int x, int y, int w = -1, int h = -1);
    SDL_Texture* getTexture() const { return m_texture; }
    void setSurface(SDL_Surface *surf)  { if (m_surface!=nullptr) SDL_FreeSurface(m_surface); m_surface = surf; }

    // Méthodes pour l'animation
    void loadAnimation(const std::string& folderPath, SDL_Renderer* renderer);
    void updateAnimation();
    void drawAnimation(SDL_Renderer* renderer, int x, int y, int w, int h);
    size_t getCurrentFrame() const { return currentFrame; }
    const std::vector<SDL_Texture*>& getAnimationFrames() const { return animationFrames; }

    void static testRegressionSprite();
};

#endif
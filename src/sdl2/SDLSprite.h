#ifndef _SPRITE_H
#define _SPRITE_H

#ifdef __MINGW64__   
#include <dirent.h>
#ifndef DT_REG
#define DT_REG  8
#endif
#ifndef DT_DIR
#define DT_DIR  4
#endif
#endif


#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>

#include <vector>
#include <string>
#include <dirent.h> 
#include <sys/types.h>  
#include <sys/stat.h>
#include <iostream>
using namespace std;

/**
 * @class SDLSprite
 * @brief Pour gérer une image avec SDL2
 */
class SDLSprite
{
private:
    SDL_Surface *m_surface; /** @brief surface*/
    SDL_Texture *m_texture; /** @brief texture*/
    bool m_hasChanged; /** @brief booléen pour savoir si la surface a changé*/

    vector<SDL_Texture*> animationFrames;
    size_t currentFrame; /** @brief numéro de la frame actuelle*/
    Uint32 lastFrameTime = 0; /** @brief temps de la dernière frame*/
    const Uint32 frameDelay = 100; /** @brief délai entre les frames en millisecondes*/

    /**
     * @brief Recherche un fichier dans un dossier.
     * @param dirPath Chemin du dossier.
     * @param filename Nom du fichier.
     * @param fullPath Chemin complet du fichier.
     * @return true si le fichier est trouvé, false sinon.
     */
    bool searchFileInDirectory(const string &dirPath, const string &filename, string &fullPath);

public:
    /**
     * @brief Constructeur de la classe SDLSprite.
     */
    SDLSprite();
    /**
     * @brief Destructeur de la classe SDLSprite.
     */
    ~SDLSprite();
    /**
     * @brief Constructeur de copie de la classe SDLSprite.
     */
    SDLSprite(const SDLSprite &im);
    /**
     * @brief Opérateur d'affectation de la classe SDLSprite.
     */
    SDLSprite &operator=(const SDLSprite &im);

    /**
     * @brief Charge une image depuis un fichier.
     * @param filename Nom du fichier.
     * @param renderer Renderer.
     */
    void loadFromFile(const char *filename, SDL_Renderer *renderer);
    /**
     * @brief Charge une image depuis la surface courante.
     * @param renderer Renderer.
     */
    void loadFromCurrentSurface(SDL_Renderer *renderer);
    /**
     * @brief Dessine l'image.
     * @param renderer Renderer.
     * @param x Position x.
     * @param y Position y.
     * @param w Largeur.
     * @param h Hauteur.
     */
    void draw(SDL_Renderer *renderer, int x, int y, int w = -1, int h = -1);
    /**
     * @brief Obtient la texture de l'image.
     * @return Texture.
     */
    SDL_Texture* getTexture() const { return m_texture; }
    /**
     * @brief Définit la surface de l'image.
     * @param surf Surface.
     */
    void setSurface(SDL_Surface *surf)  { if (m_surface!=nullptr) SDL_FreeSurface(m_surface); m_surface = surf; }

    /**
     * @brief Charge une animation.
     * @param folderPath Chemin du dossier.
     * @param renderer Renderer.
     */
    void loadAnimation(const string& folderPath, SDL_Renderer* renderer);
    /**
     * @brief Met à jour l'animation.
     */
    void updateAnimation();
    /**
     * @brief Dessine l'animation.
     * @param renderer Renderer.
     * @param x Position x.
     * @param y Position y.
     * @param w Largeur.
     * @param h Hauteur.
     */
    void drawAnimation(SDL_Renderer* renderer, int x, int y, int w, int h);
    /**
     * @brief Obtient le numéro de la frame actuelle.
     * @return Numéro de la frame actuelle.
     */
    size_t getCurrentFrame() const { return currentFrame; }
    /**
     * @brief Obtient les frames de l'animation.
     * @return Frames de l'animation.
     */
    const vector<SDL_Texture*>& getAnimationFrames() const { return animationFrames; }
    /**
     * @brief Test de régression de la classe SDLSprite.
     */
    void static testRegressionSprite();
};

#endif
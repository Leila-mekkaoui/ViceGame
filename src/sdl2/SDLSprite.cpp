#include "SDLSprite.h"
#include <cstring>
#include <iostream>

SDLSprite::SDLSprite() : m_surface(nullptr), m_texture(nullptr), m_hasChanged(false)
{

}

SDLSprite::~SDLSprite()
{
    if (m_surface != nullptr) {
        SDL_FreeSurface(m_surface);
        m_surface = nullptr;
    }
    
    if (m_texture != nullptr) {
        SDL_DestroyTexture(m_texture);
        m_texture = nullptr;
    }
    
}

SDLSprite::SDLSprite(const SDLSprite &im)
    : m_surface(nullptr), m_texture(nullptr), m_hasChanged(im.m_hasChanged)
{
    if (im.m_surface == nullptr) {
        return;
    }

    m_surface = SDL_ConvertSurfaceFormat(im.m_surface, SDL_PIXELFORMAT_ARGB8888, 0);
}

SDLSprite &SDLSprite::operator=(const SDLSprite &im)
{
    if (this != &im) {
        if (m_surface) {
            SDL_FreeSurface(m_surface);
            m_surface = nullptr;
        }
        
        if (m_texture) {
            SDL_DestroyTexture(m_texture);
            m_texture = nullptr;
        }

        if (im.m_surface) {
            m_surface = SDL_ConvertSurfaceFormat(im.m_surface, SDL_PIXELFORMAT_ARGB8888, 0);
        }

        m_hasChanged = im.m_hasChanged;
    }
    return *this;
}

bool SDLSprite::searchFileInDirectory(const std::string &dirPath, const std::string &filename, std::string &fullPath)
{
    DIR *dir = opendir(dirPath.c_str());
    if (!dir) {
        return false;  // Impossible d'ouvrir le répertoire
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != nullptr) {
        if (entry->d_name[0] == '.') continue;  // Ignorer les fichiers cachés

        std::string entryName = entry->d_name;
        std::string entryPath = dirPath + "/" + entryName;

        if (entry->d_type == DT_REG && entryName == filename) {
            fullPath = entryPath;
            closedir(dir);
            return true;  // Fichier trouvé
        }

        if (entry->d_type == DT_DIR) {
            if (searchFileInDirectory(entryPath, filename, fullPath)) {
                closedir(dir);
                return true;  // Trouvé dans un sous-dossier
            }
        }
    }

    closedir(dir);
    return false;  // Fichier non trouvé
}


void SDLSprite::loadFromFile(const char *filename, SDL_Renderer *renderer) {
    if (m_surface) {
        SDL_FreeSurface(m_surface);
    }
    
    if (m_texture) {
        SDL_DestroyTexture(m_texture);
    }

    // Recherche dans le dossier "assets" et ses sous-dossiers
    std::string foundPath;
    bool found = searchFileInDirectory("assets", filename, foundPath);

    if (!found) {
        std::cerr << "Erreur lors du chargement de l'image : Fichier non trouvé : " << filename << std::endl;
        exit(EXIT_FAILURE);
    }

    // Charge l'image à partir du chemin trouvé
    m_surface = IMG_Load(foundPath.c_str());
    if (m_surface == nullptr) {
        std::cerr << "Erreur lors du chargement de l'image : " << IMG_GetError() << std::endl;
        exit(EXIT_FAILURE);
    }

    SDL_Surface *surfaceCorrectPixelFormat = SDL_ConvertSurfaceFormat(m_surface, SDL_PIXELFORMAT_ARGB8888, 0);
    if (surfaceCorrectPixelFormat == nullptr) {
        SDL_FreeSurface(m_surface);
        std::cerr << "Erreur lors de la conversion du format de l'image : " << SDL_GetError() << std::endl;
        exit(EXIT_FAILURE);
    }

    SDL_FreeSurface(m_surface);
    m_surface = surfaceCorrectPixelFormat;

    m_texture = SDL_CreateTextureFromSurface(renderer, surfaceCorrectPixelFormat);
    if (m_texture == nullptr) {
        std::cerr << "Erreur lors de la création de la texture : " << SDL_GetError() << std::endl;
        exit(EXIT_FAILURE);
    }
}

void SDLSprite::loadFromCurrentSurface(SDL_Renderer *renderer)
{
    if (m_texture) {
        SDL_DestroyTexture(m_texture);
    }

    m_texture = SDL_CreateTextureFromSurface(renderer, m_surface);
    if (m_texture == nullptr) {
        exit(EXIT_FAILURE);
    }
}

void SDLSprite::draw(SDL_Renderer *renderer, int x, int y, int w, int h)
{
    SDL_Rect r = {x, y, (w < 0) ? m_surface->w : w, (h < 0) ? m_surface->h : h};

    if (m_hasChanged) {
        SDL_UpdateTexture(m_texture, nullptr, m_surface->pixels, m_surface->pitch);
        m_hasChanged = false;
    }

    SDL_RenderCopy(renderer, m_texture, nullptr, &r);
}

void SDLSprite::testRegressionSprite()
{   
    SDL_LogSetAllPriority(SDL_LOG_PRIORITY_VERBOSE);
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "---------- Début des tests de régression pour SDLSprite ----------");

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        SDL_LogCritical(SDL_LOG_CATEGORY_ERROR, "Échec de SDL_Init: %s", SDL_GetError());
        return;
    }
    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "SDL_Init OK");

    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
        SDL_LogCritical(SDL_LOG_CATEGORY_ERROR, "Échec de IMG_Init: %s", IMG_GetError());
        SDL_Quit();
        return;
    }
    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "IMG_Init OK");

    SDL_Window *window = SDL_CreateWindow("Test SDLSprite", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, SDL_WINDOW_SHOWN);
    if (window == nullptr) {
        SDL_LogCritical(SDL_LOG_CATEGORY_ERROR, "Échec de la création de la fenêtre: %s", SDL_GetError());
        IMG_Quit();
        SDL_Quit();
        return;
    }
    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "SDL_CreateWindow OK");

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == nullptr) {
        SDL_LogCritical(SDL_LOG_CATEGORY_ERROR, "Échec de la création du renderer: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        IMG_Quit();
        SDL_Quit();
        return;
    }
    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "SDL_CreateRenderer OK");

    {
        SDLSprite sprite;
        SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "SDLSprite instance créée et détruite (scope local)");
    }

    SDLSprite sprite;
    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "SDLSprite instance créée");
    
    sprite.loadFromFile("assets/map1.png", renderer);
    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "sprite.loadFromFile OK");

    sprite.loadFromCurrentSurface(renderer);
    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "sprite.loadFromCurrentSurface OK");

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "Renderer cleared");
    
    sprite.draw(renderer, 100, 100, -1, -1);
    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "sprite.draw OK");

    SDL_RenderPresent(renderer);
    SDL_Delay(2000);
    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "Display updated and delay OK");

    SDLSprite sprite2 = sprite;
    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "sprite2 créé (constructeur de copie)");
    
    SDLSprite sprite3(sprite);
    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "sprite3 créé (constructeur de copie)");

    sprite3.~SDLSprite();
    sprite2.~SDLSprite();
    sprite.~SDLSprite();

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Nettoyage effectué");
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Test de régression SDLSprite réussi !");
}
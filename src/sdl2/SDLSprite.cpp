#include "SDLSprite.h"
#include <cstring>
#include <iostream>
#include <cassert>
#include <algorithm>
using namespace std;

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

    // Nettoyer les frames d'animation
    for (auto frame : animationFrames) {
        if (frame != nullptr) {
            SDL_DestroyTexture(frame);
        }
    }
    animationFrames.clear();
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

void SDLSprite::loadAnimation(const std::string& folderPath, SDL_Renderer* renderer) {
    std::cout << "Tentative de chargement de l'animation depuis : " << folderPath << std::endl;

    // Nettoyer les frames existantes
    for (auto frame : animationFrames) {
        if (frame != nullptr) {
            SDL_DestroyTexture(frame);
        }
    }
    animationFrames.clear();
    currentFrame = 0;
    lastFrameTime = 0;

    // Ouvrir le dossier
    DIR* dir = opendir(folderPath.c_str());
    if (!dir) {
        std::cerr << "Erreur : Impossible d'ouvrir le dossier : " << folderPath << std::endl;
        return;
    }

    // Lire les fichiers du dossier
    std::vector<std::string> frameFiles;
    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        std::string filename = entry->d_name;
        if (filename != "." && filename != "..") {
            frameFiles.push_back(folderPath + "/" + filename);
        }
    }
    closedir(dir);

    if (frameFiles.empty()) {
        std::cerr << "Aucun fichier trouvé dans le dossier : " << folderPath << std::endl;
        return;
    }

    // Trier les fichiers par ordre alphabétique
    std::sort(frameFiles.begin(), frameFiles.end());

    // Charger chaque frame
    for (const auto& file : frameFiles) {
        SDL_Surface* surface = IMG_Load(file.c_str());
        if (!surface) {
            std::cerr << "Erreur lors du chargement de l'image : " << file << " - " << IMG_GetError() << std::endl;
            continue;
        }

        SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);

        if (!texture) {
            std::cerr << "Erreur lors de la création de la texture : " << SDL_GetError() << std::endl;
            continue;
        }

        animationFrames.push_back(texture);
    }

    if (animationFrames.empty()) {
        std::cerr << "Aucune frame d'animation n'a été chargée depuis : " << folderPath << std::endl;
    } else {
        std::cout << "Animation chargée : " << animationFrames.size() << " frames" << std::endl;
    }
}

void SDLSprite::updateAnimation() {
    if (animationFrames.empty()) {
        std::cout << "Aucune frame d'animation disponible" << std::endl;
        return;
    }

    Uint32 currentTime = SDL_GetTicks();
    if (currentTime - lastFrameTime >= frameDelay) {
        currentFrame = (currentFrame + 1) % animationFrames.size();
        lastFrameTime = currentTime;
        std::cout << "Frame mise à jour : " << currentFrame << "/" << animationFrames.size() 
                  << " (temps écoulé : " << currentTime - lastFrameTime << "ms)" << std::endl;
    }
}

void SDLSprite::drawAnimation(SDL_Renderer* renderer, int x, int y, int w, int h) {
    if (animationFrames.empty() || currentFrame >= animationFrames.size()) {
        return;
    }

    SDL_Texture* currentTexture = animationFrames[currentFrame];
    if (!currentTexture) {
        std::cout << "Erreur : texture de la frame courante invalide" << std::endl;
        return;
    }

    // Créer le rectangle de destination
    SDL_Rect destRect = {x, y, w, h};

    // Effacer l'écran avant de dessiner
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // Dessiner la frame
    SDL_RenderCopy(renderer, currentTexture, nullptr, &destRect);
}

void SDLSprite::testRegressionSprite()
{
    cout << "---------- Début des tests de régression pour SDLSprite ----------" << endl;
    
    // Test 1: Initialisation SDL
    cout << "Test 1: Initialisation SDL..." << endl;
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        cerr << "Erreur lors de l'initialisation de SDL : " << SDL_GetError() << endl;
        exit(EXIT_FAILURE);
    }
    cout << "Test 1 réussi" << endl;

    // Test 2: Création de la fenêtre et du renderer
    cout << "Test 2: Création de la fenêtre et du renderer..." << endl;
    SDL_Window *window = SDL_CreateWindow("Test SDLSprite", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 640, 480, SDL_WINDOW_SHOWN);
    assert(window != nullptr);

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    assert(renderer != nullptr);
    cout << "Test 2 réussi" << endl;

    // Test 3: Constructeur par défaut
    cout << "Test 3: Constructeur par défaut..." << endl;
    SDLSprite sprite;
    assert(sprite.getTexture() == nullptr);
    cout << "Test 3 réussi" << endl;

    // Test 4: Chargement d'image
    cout << "Test 4: Chargement d'image..." << endl;
    sprite.loadFromFile("player.png", renderer);
    assert(sprite.getTexture() != nullptr);
    cout << "Test 4 réussi" << endl;

    // Test 5: Affichage
    cout << "Test 5: Affichage..." << endl;
    sprite.draw(renderer, 100, 100, 32, 32);
    cout << "Test 5 réussi" << endl;

    // Test 6: Nettoyage
    cout << "Test 6: Nettoyage..." << endl;
    sprite = SDLSprite();
    assert(sprite.getTexture() == nullptr);
    cout << "Test 6 réussi" << endl;

    // Nettoyage SDL
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    cout << "---------- Tous les tests de régression ont réussi ----------" << endl;
}
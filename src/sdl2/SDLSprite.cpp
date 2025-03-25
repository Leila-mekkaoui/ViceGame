#include "SDLSprite.h"
#include <iostream>
#include <cstring>
#include <cassert>

using namespace std;

SDLSprite::SDLSprite() : m_surface(nullptr), m_texture(nullptr), m_hasChanged(false)
{
}

SDLSprite::~SDLSprite()
{
    if (m_surface) {
        SDL_FreeSurface(m_surface);
        m_surface = nullptr;
    }
    if (m_texture) {
        SDL_DestroyTexture(m_texture);
        m_texture = nullptr;  
    }
    

    m_surface = nullptr;
    m_texture = nullptr;
    m_hasChanged = false;
}

SDLSprite::SDLSprite(const SDLSprite &im)
    : m_surface(nullptr), m_texture(nullptr), m_hasChanged(im.m_hasChanged)
{
    assert(im.m_surface != nullptr);  // Vérifier que l'objet source contient bien une surface

    // Convertir le format de la surface
    m_surface = SDL_ConvertSurfaceFormat(im.m_surface, SDL_PIXELFORMAT_ARGB8888, 0);
    if (m_surface == nullptr) {
        cout << "Error: Failed to convert surface format!" << endl;
        SDL_Quit();
        exit(1);  // Quitter en cas d'erreur de conversion
    }

    m_texture = nullptr;
}



SDLSprite &SDLSprite::operator=(const SDLSprite &im)
{
    if (this != &im)
    {
        // Libère les anciennes ressources
        if (m_surface) SDL_FreeSurface(m_surface);
        if (m_texture) SDL_DestroyTexture(m_texture);

        // Copie la surface
        m_surface = SDL_ConvertSurfaceFormat(im.m_surface, SDL_PIXELFORMAT_ARGB8888, 0);
        assert(m_surface != nullptr);

        // Assurez-vous que la texture est reconstruite plus tard, via une fonction spécifique
        m_texture = nullptr;

        // Copie l'état de "m_hasChanged"
        m_hasChanged = im.m_hasChanged;
    }
    return *this;
}





void SDLSprite::loadFromFile(const char *filename, SDL_Renderer *renderer)
{
    if (m_surface) SDL_FreeSurface(m_surface);
    if (m_texture) SDL_DestroyTexture(m_texture);
    
    m_surface = IMG_Load(filename);
    if (m_surface == nullptr)
    {
        string nfn = string("../") + filename;
        cout << "Error: cannot load " << filename << ". Trying " << nfn << endl;
        m_surface = IMG_Load(nfn.c_str());
        if (m_surface == nullptr)
        {
            nfn = string("../") + nfn;
            m_surface = IMG_Load(nfn.c_str());
        }
    }
    if (m_surface == nullptr)
    {
        cout << "Error: cannot load " << filename << endl;
        SDL_Quit();
        exit(1);
    }

    SDL_Surface *surfaceCorrectPixelFormat = SDL_ConvertSurfaceFormat(m_surface, SDL_PIXELFORMAT_ARGB8888, 0);
    SDL_FreeSurface(m_surface);
    m_surface = surfaceCorrectPixelFormat;

    m_texture = SDL_CreateTextureFromSurface(renderer, surfaceCorrectPixelFormat);
    if (m_texture == NULL)
    {
        cout << "Error: problem to create the texture of " << filename << endl;
        SDL_Quit();
        exit(1);
    }
}

void SDLSprite::loadFromCurrentSurface(SDL_Renderer *renderer)
{
    m_texture = SDL_CreateTextureFromSurface(renderer, m_surface);
    if (m_texture == nullptr)
    {
        cout << "Error: problem to create the texture from surface " << endl;
        SDL_Quit();
        exit(1);
    }
}

void SDLSprite::draw(SDL_Renderer *renderer, int x, int y, int w, int h)
{
    int ok;
    SDL_Rect r;
    r.x = x;
    r.y = y;
    r.w = (w < 0) ? m_surface->w : w;
    r.h = (h < 0) ? m_surface->h : h;

    if (m_hasChanged)
    {
        ok = SDL_UpdateTexture(m_texture, nullptr, m_surface->pixels, m_surface->pitch);
        assert(ok == 0);
        m_hasChanged = false;
    }

    ok = SDL_RenderCopy(renderer, m_texture, nullptr, &r);
    assert(ok == 0);
}


void SDLSprite::testRegressionSprite()
{   
    cout << "---------- Début des tests de régression pour SpriteSDL ----------" << endl;
    assert(SDL_Init(SDL_INIT_VIDEO) == 0);
    cout << "SDL_Init OK" << endl;
    assert(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG);
    cout << "IMG_Init OK" << endl;

    SDL_Window *window = SDL_CreateWindow("Test SDLSprite", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, SDL_WINDOW_SHOWN);
    assert(window != nullptr);
    cout << "SDL_CreateWindow OK" << endl;

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    assert(renderer != nullptr);
    cout << "SDL_CreateRenderer OK" << endl;

    {
        SDLSprite sprite;
        cout << "SDLSprite instance created and destroyed" << endl;
    }

    SDLSprite sprite;
    cout << "SDLSprite instance created" << endl;
    sprite.loadFromFile("assets/map1.png", renderer);
    cout << "sprite.loadFromFile OK" << endl;

    // Test création de texture
    sprite.loadFromCurrentSurface(renderer);
    cout << "sprite.loadFromCurrentSurface OK" << endl;

    // Test affichage
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    cout << "Renderer cleared" << endl;
    
    sprite.draw(renderer, 100, 100, -1, -1); 
    cout << "sprite.draw OK" << endl;

    SDL_RenderPresent(renderer);
    SDL_Delay(2000); 
    cout << "Display updated and delay OK" << endl;

    // Test copie, mais pas d'assignation
    SDLSprite sprite2 = sprite;  // Utilisation du constructeur de copie
    cout << "sprite2 created using copy constructor" << endl;
    SDLSprite sprite3(sprite);   // Utilisation du constructeur de copie
    cout << "sprite3 created using copy constructor" << endl;

    // Nettoyage
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
    cout << "Cleanup done" << endl;

    cout << "Test de régression SDLSprite OK!!!" << endl;
}

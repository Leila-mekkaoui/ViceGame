#include <cassert>
#include <time.h>
#include <stdlib.h>
#include <iostream>
#include <vector>
#include <cstdlib> 
#include <ctime> 

#include "SDLGame.h"

using namespace std;

const int SPRITE_SIZE = 32;

float temps()
{
    return float(SDL_GetTicks()) / CLOCKS_PER_SEC; // conversion des ms en secondes en divisant par 1000
}

// ============= CLASS SDLJEU =============== //

// Ajoutez un vecteur pour stocker les sprites des objets
std::vector<SDLSprite> im_objets;

SDLGame::SDLGame() : jeu()
{
    // Initialisation de la SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        cout << "Erreur lors de l'initialisation de la SDL : " << SDL_GetError() << endl;
        SDL_Quit();
        exit(1);
    }

    if (TTF_Init() != 0)
    {
        cout << "Erreur lors de l'initialisation de la SDL_ttf : " << TTF_GetError() << endl;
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

    // if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0)
    // {
    //     cout << "SDL_mixer could not initialize! SDL_mixer Error: " << Mix_GetError() << endl;
    //     cout << "No sound !!!" << endl;
    //     // SDL_Quit();exit(1);
    //     withSound = false;
    // }
    // else
    //     withSound = true;

    int dimx, dimy;
    dimx = jeu.getActive().getDimX();
    dimy = jeu.getActive().getDimY();
    dimx = dimx * SPRITE_SIZE;
    dimy = dimy * SPRITE_SIZE;

    // Creation de la fenetre
    window = SDL_CreateWindow("Vice", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 960, 640, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (window == nullptr)
    {
        cout << "Erreur lors de la creation de la fenetre : " << SDL_GetError() << endl;
        SDL_Quit();
        exit(1);
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // IMAGES

    im_player.loadFromFile("player.png", renderer);
    im_trap.loadFromFile("TRAP.png", renderer);
    im_warning.loadFromFile("WARNING.png", renderer);
    im_crane.loadFromFile("CRANE.png", renderer);
    im_door.loadFromFile("DOOR.png", renderer);

    im_miror.loadFromFile("vin.png", renderer);
    im_piece.loadFromFile("miror.png", renderer);
    im_vin.loadFromFile("piece.png", renderer);
    im_knight.loadFromFile("boss1.png", renderer);
    im_skeleton.loadFromFile("andrew.png", renderer);
    im_monster.loadFromFile("monster.png", renderer);
    im_monsterFinal1.loadFromFile("monster.png", renderer);
    im_monsterFinal2.loadFromFile("monster.png", renderer);
    im_monsterFinal3.loadFromFile("monster.png", renderer);

    im_guideb.loadFromFile("guideb.png", renderer);
    im_guidem.loadFromFile("guidem.png", renderer);

    im_heartb.loadFromFile("heartb.png", renderer);
    im_heartd.loadFromFile("heartd.png", renderer);
    im_heartp.loadFromFile("heartp.png", renderer);

    im_arbalet.loadFromFile("arbalet.png", renderer);
    im_arch.loadFromFile("arch.png", renderer);
    im_cavalier.loadFromFile("cavalier.png", renderer);
    im_farmer.loadFromFile("farmer.png", renderer);

    im_panda.loadFromFile("panda.png", renderer);

    // Initialize font with fallback paths
    font = TTF_OpenFont("assets/DejaVuSansCondensed.ttf", 24); // Check in assets folder
    if (font == nullptr) {
        font = TTF_OpenFont("DejaVuSansCondensed.ttf", 24); // Check in root folder
    }
    if (font == nullptr) {
        cout << "Failed to load font! SDL_TTF Error: " << TTF_GetError() << endl;
        SDL_Quit();
        exit(1);
    }

    // // SONS
    // if (withSound)
    // {
    //     sound = Mix_LoadWAV("assets/son.wav");
    //     if (sound == nullptr)
    //         sound = Mix_LoadWAV("../assets/son.wav");
    //     if (sound == nullptr)
    //     {
    //         cout << "Failed to load son.wav! SDL_mixer Error: " << Mix_GetError() << endl;
    //         SDL_Quit();
    //         exit(1);
    //     }
    // }
}

SDLGame::~SDLGame() {

    cleanSprites(); 

    if (font) {
        TTF_CloseFont(font);
        font = nullptr;
    }
    if (renderer) {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }
    if (window) {
        SDL_DestroyWindow(window);
        window = nullptr;
    }

    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
}

void SDLGame::cleanSprites() {
    im_player = SDLSprite();
    im_background = SDLSprite();

    im_trap = SDLSprite();
    im_warning = SDLSprite();
    im_crane = SDLSprite();
    im_door = SDLSprite();
    im_miror = SDLSprite();
    im_piece = SDLSprite();
    im_vin = SDLSprite();

    im_boss = SDLSprite();
    im_panda = SDLSprite();

    im_knight = SDLSprite();
    im_skeleton = SDLSprite();
    im_monster = SDLSprite();
    im_monsterFinal1 = SDLSprite();
    im_monsterFinal2 = SDLSprite();
    im_monsterFinal3 = SDLSprite();
    im_guideb = SDLSprite();
    im_guidem = SDLSprite();

    im_heartp = SDLSprite();
    im_heartd = SDLSprite();
    im_heartb = SDLSprite();

    im_arbalet = SDLSprite();
    im_arch = SDLSprite();
    im_cavalier = SDLSprite();
    im_farmer = SDLSprite();

}



// SDLGame::~SDLGame() {
//     // Détruire les sprites en premier
//     im_player.~SDLSprite();
//     im_background.~SDLSprite();

//     im_trap.~SDLSprite();
//     im_warning.~SDLSprite();
//     im_crane.~SDLSprite();
//     im_door.~SDLSprite();
//     im_miror.~SDLSprite();
//     im_piece.~SDLSprite();
//     im_vin.~SDLSprite();

//     im_boss.~SDLSprite();

//     im_knight.~SDLSprite();
//     im_skeleton.~SDLSprite();
//     im_monster.~SDLSprite();
//     im_monsterFinal1.~SDLSprite();
//     im_monsterFinal2.~SDLSprite();
//     im_monsterFinal3.~SDLSprite();
//     im_guideb.~SDLSprite();
//     im_guidem.~SDLSprite();

//     im_heartp.~SDLSprite();
//     im_heartd.~SDLSprite();
//     im_heartb.~SDLSprite();

//     im_arbalet.~SDLSprite();
//     im_arch.~SDLSprite();
//     im_cavalier.~SDLSprite();
//     im_farmer.~SDLSprite();

//     im_panda.~SDLSprite();

//     // Puis les autres ressources SDL
//     if (font) {
//         TTF_CloseFont(font);
//         font = nullptr;
//     }
//     if (renderer) {
//         SDL_DestroyRenderer(renderer);
//         renderer = nullptr;
//     }
//     if (window) {
//         SDL_DestroyWindow(window);
//         window = nullptr;
//     }

//     TTF_Quit();
//     IMG_Quit();
//     SDL_Quit();
// }

void SDLGame::sdlDisplay()
{
    SDL_SetRenderDrawColor(renderer, 230, 240, 255, 255);
    SDL_RenderClear(renderer);

    const Map &map = jeu.getActive();
    const Player &ply = jeu.getConstPly();
    //const Boss &boss = jeu.getConstBoss();
    const Mob &knight = jeu.getConstKnight();
    const Mob &skeleton = jeu.getConstSkeleton();
    const Mob &monster = jeu.getConstMonster();
    const Mob &monsterFinal1 = jeu.getConstMonsterFinal1();
    const Mob &monsterFinal2 = jeu.getConstMonsterFinal2();
    const Mob &monsterFinal3 = jeu.getConstMonsterFinal3();
    const Mob &guide = jeu.getConstGuide();

    int dimx = (map.getDimX()-1) * SPRITE_SIZE; //ici si on remet 31 dans map.h alors on doit faire -1
    int dimy = map.getDimY() * SPRITE_SIZE;

    // Afficher l'image de fond en arrière-plan
    SDL_Rect rectBackground = { 0, 0, dimx, dimy };

    string backgroundImagePathString;

    int mapID = jeu.getActive().getIdentifiant();
    if (mapID == 7 && jeu.getBossDefeated()) {
        backgroundImagePathString = "map5_win.png";
    }
    else {
        backgroundImagePathString = "map" + to_string(mapID) + ".png";  
    }
    const char* backgroundImagePath = backgroundImagePathString.c_str();
    im_background.loadFromFile(backgroundImagePath, renderer);
        
    SDL_RenderCopy(renderer, im_background.getTexture(), nullptr, &rectBackground);

    int currentObjectType = 1;

    for (int x = 0; x < map.getDimX(); ++x){
        for (int y = 0; y < map.getDimY(); ++y)
            if (map.getXY(x, y) == 'X')
            im_trap.draw(renderer, x * SPRITE_SIZE, y * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE);
            else if (map.getXY(x, y) == '!')
            im_warning.draw(renderer, x * SPRITE_SIZE, y * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE);
            else if (map.getXY(x, y) == 'S')
            im_crane.draw(renderer, x * SPRITE_SIZE, y * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE);
            else if (map.getXY(x, y) == '|')
            im_door.draw(renderer, x * SPRITE_SIZE, y * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE);
            else if (map.getXY(x, y) == 'V' && jeu.getIndex() == 2)
            im_panda.draw(renderer, x * SPRITE_SIZE, y * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE);
            else if (map.getXY(x, y) == 'o') {
                std::pair<int, int> position = {x, y};
            
                if (objectTypes.find(position) == objectTypes.end()) {
                    objectTypes[position] = currentObjectType;
                    currentObjectType++;
                    if (currentObjectType > 3) currentObjectType = 1;
                }
            
                int objectType = objectTypes[position];
            
                switch (objectType) {
                    case 1:
                        im_miror.draw(renderer, x * SPRITE_SIZE, y * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE);
                        break;
                    case 2:
                        im_piece.draw(renderer, x * SPRITE_SIZE, y * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE);
                        break;
                    case 3:
                        im_vin.draw(renderer, x * SPRITE_SIZE, y * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE);
                        break;
                }
            
                collectedObjects.insert(position);
            }
            else if (map.getXY(x, y) == 'V') {
                std::pair<int, int> position = {x, y};

                if (villagerTypes.find(position) == villagerTypes.end()) {
                    villagerTypes[position] = currentObjectType;
                    currentObjectType++;
                    if (currentObjectType > 4) currentObjectType = 1; // Limitez à 2 types pour les villageois
                }

                int villagerType = villagerTypes[position];

                switch (villagerType) {
                    case 1:
                        im_arbalet.draw(renderer, x * SPRITE_SIZE, y * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE);
                        break;
                    case 2:
                        im_arch.draw(renderer, x * SPRITE_SIZE, y * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE);
                        break;
                    case 3:
                        im_cavalier.draw(renderer, x * SPRITE_SIZE, y * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE);
                        break;
                    case 4:
                        im_farmer.draw(renderer, x * SPRITE_SIZE, y * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE);
                        break;
                }
            }
                        
            
        }
                

    SDL_Rect rectPlayer = { ply.getX() * SPRITE_SIZE, ply.getY() * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE };
    SDL_RenderCopy(renderer, im_player.getTexture(), nullptr, &rectPlayer);

    SDL_Rect positionTitre;
    positionTitre.x = 270;
    positionTitre.y = 49;
    positionTitre.w = 100;
    positionTitre.h = 30;
    SDL_RenderCopy(renderer, font_im.getTexture(), nullptr, &positionTitre);

    // Afficher les vies du joueur
    int playerLives = jeu.getConstPly().getLives();

    // Afficher autant de coeurs que de vies
    
    
    for (int i = 0; i < playerLives; ++i) {
        int coreX = 10 + i * (SPRITE_SIZE + 10); // Position en haut à gauche
        int coreY = 10; 
        im_heartp.draw(renderer, coreX, coreY, SPRITE_SIZE, SPRITE_SIZE);
    }

    // Afficher les coeurs perdus
    for (int i = playerLives; i < 3 /*jeu.getConstPly().getMaxVies()*/; ++i) {
        int coreX = 10 + i * (SPRITE_SIZE + 10); // Position en haut à gauche
        int coreY = 10; 
        im_heartd.draw(renderer, coreX, coreY, SPRITE_SIZE, SPRITE_SIZE);
    }


    // Render les mobs
    if (jeu.getIndex() == 4){
        SDL_Rect rectknight = { knight.getX()* SPRITE_SIZE, knight.getY() * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE };
        SDL_RenderCopy(renderer, im_knight.getTexture(), nullptr, &rectknight);

        SDL_Rect rectSkeleton = { skeleton.getX()* SPRITE_SIZE, skeleton.getY() * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE };
        SDL_RenderCopy(renderer, im_skeleton.getTexture(), nullptr, &rectSkeleton);

        SDL_Rect rectMonster = { monster.getX()* SPRITE_SIZE, monster.getY() * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE };
        SDL_RenderCopy(renderer, im_monster.getTexture(), nullptr, &rectMonster);
    }

    if (jeu.getIndex() == 9){
        SDL_Rect rectMonsterFinal1 = { monsterFinal1.getX()* SPRITE_SIZE, monsterFinal1.getY() * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE };
        SDL_RenderCopy(renderer, im_monsterFinal1.getTexture(), nullptr, &rectMonsterFinal1);

        if (jeu.getFinalPhase()>1){
            SDL_Rect rectMonsterFinal2 = { monsterFinal2.getX()* SPRITE_SIZE, monsterFinal2.getY() * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE };
            SDL_RenderCopy(renderer, im_monsterFinal2.getTexture(), nullptr, &rectMonsterFinal2);
        }

        if (jeu.getFinalPhase()>2){
            SDL_Rect rectMonsterFinal3 = { monsterFinal3.getX()* SPRITE_SIZE, monsterFinal3.getY() * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE };
            SDL_RenderCopy(renderer, im_monsterFinal3.getTexture(), nullptr, &rectMonsterFinal3);
        }
    }


    // DIALOGUEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEE
    if (jeu.getDialogue().getDialogueCount() > 0) {
        SDL_Rect rectDialogue = {50, 500, 860, 100}; 
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); 
        SDL_RenderFillRect(renderer, &rectDialogue);

        std::string dialogueText = jeu.getDialogue().getDialogue(0);

        if (font) {
            SDL_Color textColor = {255, 255, 255};
            size_t maxWidth = 75; // vous pouvez changer le nbr de mots max ici
            std::string line1, line2;

            // coupe le txt en fct du nbr de mots maximum
            size_t spacePos = dialogueText.find_last_of(' ', maxWidth);
            if (spacePos != std::string::npos && dialogueText.size() > maxWidth) {
                line1 = dialogueText.substr(0, spacePos);
                line2 = dialogueText.substr(spacePos + 1);
            } else {
                line1 = dialogueText;
            }

            SDL_Surface *textSurface1 = TTF_RenderUTF8_Blended(font, line1.c_str(), textColor);
            if (textSurface1) {
                SDL_Texture *textTexture1 = SDL_CreateTextureFromSurface(renderer, textSurface1);
                SDL_Rect textRect1 = {60, 510, textSurface1->w, textSurface1->h};
                SDL_RenderCopy(renderer, textTexture1, nullptr, &textRect1);

                SDL_FreeSurface(textSurface1);
                SDL_DestroyTexture(textTexture1);
            } else {
                cerr << "Failed to render text surface! SDL_TTF Error: " << TTF_GetError() << endl;
            }

            if (!line2.empty()) {
                SDL_Surface *textSurface2 = TTF_RenderUTF8_Blended(font, line2.c_str(), textColor);
                if (textSurface2) {
                    SDL_Texture *textTexture2 = SDL_CreateTextureFromSurface(renderer, textSurface2);
                    SDL_Rect textRect2 = {60, 540, textSurface2->w, textSurface2->h};
                    SDL_RenderCopy(renderer, textTexture2, nullptr, &textRect2);

                    SDL_FreeSurface(textSurface2);
                    SDL_DestroyTexture(textTexture2);
                } else {
                    cerr << "Failed to render text surface! SDL_TTF Error: " << TTF_GetError() << endl;
                }
            }
        } else {
            cerr << "Font not initialized!" << endl;
        }
    }
    // FIN  DIALOGUEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEE


    SDL_Rect rectGuide = { guide.getX()* SPRITE_SIZE, guide.getY() * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE };

    if (jeu.getIndex() < 8) {
        SDL_RenderCopy(renderer, im_guideb.getTexture(), nullptr, &rectGuide);
    } else if (jeu.getIndex() <10) {
        if(jeu.getGuideExit() == false) {
            SDL_RenderCopy(renderer, im_guidem.getTexture(), nullptr, &rectGuide);
        }

    }
    // Afficher les coeurs du boss

    int coreBoss = jeu.getConstBoss().getLife();
    int allCoreBoss = jeu.getConstBoss().getMaxLife();
    if (jeu.getIndex()==6){
        for (int i = 0; i < coreBoss; ++i) {
            int coreX = 960 - (i + 1) * (SPRITE_SIZE + 10); // Position en haut à droite
            int coreY = 10;
            im_heartb.draw(renderer, coreX, coreY, SPRITE_SIZE, SPRITE_SIZE);
        }
    }
    // Afficher les coeurs perdus du boss
    for (int i = coreBoss; i < allCoreBoss; ++i) {
        int coreX = 960 - (i + 1) * (SPRITE_SIZE + 10); // Position en haut à droite
        int coreY = 10; 
        im_heartd.draw(renderer, coreX, coreY, SPRITE_SIZE, SPRITE_SIZE);
    }

    //im_heartb.draw(renderer, 25, 25, SPRITE_SIZE, SPRITE_SIZE);
}

void SDLGame::sdlMenu() 
{
    bool inMenu = true;
    bool inTutorial = false; // Flag pour savoir si on est dans le tutoriel
    SDL_Event events;

    SDLSprite im_menu;
    SDLSprite im_tutorial; // Sprite pour le tutoriel
    im_menu.loadFromFile("menu.png", renderer);
    im_tutorial.loadFromFile("tuto.png", renderer); // Charger l'image du tutoriel

    while (inMenu)
    {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        if (inTutorial)
        {
            // Afficher l'image du tutoriel
            SDL_Rect rectTutorial = {0, 0, 960, 640};
            SDL_RenderCopy(renderer, im_tutorial.getTexture(), nullptr, &rectTutorial);
        }
        else
        {
            // Afficher le menu principal
            SDL_Rect rectMenu = {0, 0, 960, 640};
            SDL_RenderCopy(renderer, im_menu.getTexture(), nullptr, &rectMenu);
        }

        SDL_RenderPresent(renderer);

        while (SDL_PollEvent(&events))
        {
            if (events.type == SDL_QUIT)
            {
                jeu.setQuit(true);
                inMenu = false;
            }
            else if (events.type == SDL_KEYDOWN)
            {
                if (events.key.keysym.sym == SDLK_RETURN)
                {
                    // Lancer le jeu depuis le menu principal ou le tutoriel
                    inMenu = false;
                }
                else if (events.key.keysym.sym == SDLK_t)
                {
                    // Passer au tutoriel
                    inTutorial = true;
                }
                else if (events.key.keysym.sym == SDLK_ESCAPE && inTutorial)
                {
                    // Retourner au menu principal depuis le tutoriel
                    inTutorial = false;
                }
            }
        }

        SDL_Delay(16);
    }
}

void SDLGame::sdlLoop()
{
    SDL_Event events;
    Uint32 t = SDL_GetTicks(), nt;

    sdlMenu();

    // Boucle de Jeu SDL
    while (!jeu.getQuit())
    {
        nt = SDL_GetTicks();
        if (nt - t > 10)
        {
            jeu.automaticActions();
            t = nt;
        }

        // Events :
        while (SDL_PollEvent(&events))
        {
            if (events.type == SDL_QUIT)
                jeu.setQuit(true); 
            else if (events.type == SDL_KEYDOWN)
            {
                switch (events.key.keysym.sym)
                {
                case SDLK_z:
                    jeu.keyboardAction('z');
                    break;
                case SDLK_s:
                    jeu.keyboardAction('s');
                    break;
                case SDLK_q:
                    jeu.keyboardAction('q');
                    break;
                case SDLK_d:
                    jeu.keyboardAction('d');
                    break;
                case SDLK_r:
                    jeu.keyboardAction('r');
                    break;
                case SDLK_x:
                    jeu.keyboardAction('x');
                    break;
                case SDLK_RETURN: 
                    if (jeu.getDialogue().getDialogueCount() > 0) {
                        jeu.getDialogue().removeDialogue(0); 
                    }
                    break;
                case SDL_SCANCODE_ESCAPE:
                    jeu.keyboardAction('x');
                    break;
                default:
                    break;
                }
            }
        }

        
        sdlDisplay();

       
        SDL_RenderPresent(renderer);

        
        SDL_Delay(16); // ~60 FPS
    }
}

void SDLGame::testRegressionJeuSDL() {
    cout << "---------- Début des tests de régression pour jeu sdllll ----------" << endl;
    cout << "Création de l'objet SDLJeu..." << endl;
    SDLGame testJeu;
    cout << "Vérification de la fenêtre..." << endl;
    assert(testJeu.window);
    cout << "Vérification du renderer..." << endl;
    assert(testJeu.renderer);

    cout << "Affichage du jeu..." << endl;
    testJeu.sdlDisplay();
    
    cout << "Création d'un événement SDL_QUIT..." << endl;
    SDL_Event event;
    event.type = SDL_QUIT;
    SDL_PushEvent(&event);
    cout << "Début de la boucle SDL..." << endl;
    testJeu.sdlLoop();
    
    cout << "Tous les tests passent !" << endl;
}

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

// taille des sprites en fonction de la fenêtre
int calculateSpriteSize(int windowWidth, int windowHeight, int mapWidth, int mapHeight) {
    int spriteSizeX = windowWidth / mapWidth;
    int spriteSizeY = windowHeight / mapHeight;
    return min(spriteSizeX, spriteSizeY);
}

// ============= CLASS SDLJEU =============== //

// stocke les sprites des objets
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

    // Initialisation de SDL_mixer pour l'audio
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0)
    {
        cout << "Erreur lors de l'initialisation de SDL_mixer : " << Mix_GetError() << endl;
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
    im_crane_r.loadFromFile("CRANER.png", renderer);
    im_door.loadFromFile("DOOR.png", renderer);

    im_miror.loadFromFile("vin.png", renderer);
    im_piece.loadFromFile("miror.png", renderer);
    im_vin.loadFromFile("piece.png", renderer);
    im_knight.loadFromFile("boss1.png", renderer);
    im_skeleton.loadFromFile("andrew.png", renderer);
    im_monster.loadFromFile("monster.png", renderer);
    im_monsterFinal1.loadFromFile("monster_final.png", renderer);
    im_monsterFinal2.loadFromFile("monster_final.png", renderer);
    im_monsterFinal3.loadFromFile("monster_final.png", renderer);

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


    font = TTF_OpenFont("assets/DejaVuSansCondensed.ttf", 24); // Check in assets folder
    if (font == nullptr) {
        font = TTF_OpenFont("DejaVuSansCondensed.ttf", 24); // Check in root folder
    }
    if (font == nullptr) {
        cout << "Failed to load font! SDL_TTF Error: " << TTF_GetError() << endl;
        SDL_Quit();
        exit(1);
    }

    // Chargement du son de fond
    sound = Mix_LoadWAV("assets/son/son.wav");
    if (sound == nullptr) {
        cout << "Erreur lors du chargement du son de fond : " << Mix_GetError() << endl;
        SDL_Quit();
        exit(1);
    }
    
    // Lecture du son en boucle (-1 signifie boucle infinie)
    if (Mix_PlayChannel(-1, sound, -1) < 0) {
        cout << "Erreur lors de la lecture du son : " << Mix_GetError() << endl;
    }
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
    
    // Arrêt et nettoyage de SDL_mixer
    Mix_HaltChannel(-1);
    Mix_FreeChunk(sound);
    Mix_CloseAudio();
    
    SDL_Quit();
}

void SDLGame::cleanSprites() {
    im_player = SDLSprite();
    im_background = SDLSprite();
    creditSprite = SDLSprite();
    idle_pandaSprite = SDLSprite();

    im_trap = SDLSprite();
    im_warning = SDLSprite();
    im_crane = SDLSprite();
    im_crane_r = SDLSprite();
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

void SDLGame::sdlDisplay()
{
    // if (!animationLoaded_idle_panda) {
    //     cout << "Chargement de l'animation idle_panda..." << endl;
    //     idle_pandaSprite.loadAnimation("assets/idle_panda_frames", renderer);
    //     animationLoaded_idle_panda = true;

    //     // Vérification de la texture
    //     SDL_Texture* pandaTexture = idle_pandaSprite.getTexture();
    //     if (pandaTexture == nullptr) {
    //         cout << "ERREUR: La texture de idle_panda n'a pas été chargée correctement." << endl;
    //     } else {
    //         int width, height;
    //         SDL_QueryTexture(pandaTexture, nullptr, nullptr, &width, &height);
    //         cout << "Animation idle_panda chargée avec succès. Dimensions: " << width << "x" << height << endl;
    //     }
    // }

    // idle_pandaSprite.updateAnimation();
    // cout << "Animation idle_panda mise à jour." << endl;

    // idle_pandaSprite.drawAnimation(renderer, 0, 0, 100, 100);
    // cout << "Animation idle_panda dessinée à la position (100, 100)." << endl;

    if (jeu.getGameFinished()) {
        
        
        // Charger l'animation une seule fois
        
        if (!animationLoaded_credits) {
            creditSprite.loadAnimation("assets/idle_panda_frames", renderer);
            animationLoaded_credits = true;
        }

        


        // Mettre à jour et afficher l'animation
        creditSprite.updateAnimation();
        
        
        // Obtenir la taille de la fenêtre
        int windowWidth, windowHeight;
        SDL_GetWindowSize(window, &windowWidth, &windowHeight);
        
        // Afficher l'animation en plein écran
        creditSprite.drawAnimation(renderer, 0, 0, windowWidth, windowHeight);
        
        
        // S'assurer que le rendu est effectué
        SDL_RenderPresent(renderer);
        return;
    }

    // fond selon la carte
    int mapID = jeu.getActive().getIdentifiant();
    switch (mapID) {
        case 4:
            SDL_SetRenderDrawColor(renderer, 135, 133, 121, 255); // musée
            break;
        case 7:
        case 11:
            SDL_SetRenderDrawColor(renderer, 61, 37, 59, 255); // colère
            break;
        case 10:
            SDL_SetRenderDrawColor(renderer, 29, 25, 27, 255); // mob final
            break;
        case 5:
            SDL_SetRenderDrawColor(renderer, 23, 20, 36, 255); // boss final
            break;
        case 3:
            SDL_SetRenderDrawColor(renderer, 117, 186, 246, 255); // boss final
            break;
        default:
            SDL_SetRenderDrawColor(renderer, 114, 117, 27, 255); // herbe
            break;
    }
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

    // taille actuelle de la fenêtre
    int windowWidth, windowHeight;
    SDL_GetWindowSize(window, &windowWidth, &windowHeight);

    // calculer la taille des sprites en fonction de la fenêtre
    int currentSpriteSize = calculateSpriteSize(windowWidth, windowHeight, map.getDimX(), map.getDimY());

    // dimensions de la carte
    int dimx = (map.getDimX()-1) * currentSpriteSize;
    int dimy = map.getDimY() * currentSpriteSize;

    // centre la carte dans la fenêtre
    int offsetX = (windowWidth - dimx) / 2;
    int offsetY = (windowHeight - dimy) / 2;

    // affiche l'image de fond en arrière-plan
    SDL_Rect rectBackground = { offsetX, offsetY, dimx, dimy };

    string backgroundImagePathString;
    
    if (jeu.getBossDefeated(jeu.getConstBossFinal()) && mapID == 10) {
        backgroundImagePathString = "map10_win.png";
    }
    else if (jeu.getBossDefeated(jeu.getConstBossColere()) && mapID == 7) {
        backgroundImagePathString = "map7_win.png";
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
            im_trap.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
            else if (map.getXY(x, y) == '!')
            im_warning.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
            else if (map.getXY(x, y) == 'S')
                if (jeu.getIndex() <8){
                    im_crane.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
                }
                else{
                    im_crane_r.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
                }
            else if (map.getXY(x, y) == '|')
            im_door.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
            else if (map.getXY(x, y) == 'V' && jeu.getIndex() == 2)
            im_panda.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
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
                        im_miror.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
                        break;
                    case 2:
                        im_piece.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
                        break;
                    case 3:
                        im_vin.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
                        break;
                }
            
                collectedObjects.insert(position);
            }
            else if (map.getXY(x, y) == 'V') {
                std::pair<int, int> position = {x, y};

                if (villagerTypes.find(position) == villagerTypes.end()) {
                    villagerTypes[position] = currentObjectType;
                    currentObjectType++;
                    if (currentObjectType > 4) currentObjectType = 1; // limite à 4 draw différents
                }

                int villagerType = villagerTypes[position];

                switch (villagerType) {
                    case 1:
                        im_arbalet.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
                        break;
                    case 2:
                        im_arch.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
                        break;
                    case 3:
                        im_cavalier.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
                        break;
                    case 4:
                        im_farmer.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
                        break;
                }
            }
                        
            
        }
                
        // Vérifier si le joueur est devant un villageois
        bool isNearVillager = false;
        for (int x = 0; x < map.getDimX(); ++x) {
            for (int y = 0; y < map.getDimY(); ++y) {
                if (map.getXY(x, y) == 'V' && ply.getX() == x && ply.getY() == y+1) {
                    isNearVillager = true;
                    
                    // Déterminer le type de villageois à cette position
                    std::pair<int, int> position = {x, y};
                    int villagerType = villagerTypes[position];
                    
                    // Charger des dialogues différents selon le type de villageois
                    switch (villagerType) {
                        case 1:
                            jeu.loadDialoguesForMap(11);
                            break;
                        case 2:
                            jeu.loadDialoguesForMap(12);
                            break;
                        case 3:
                            jeu.loadDialoguesForMap(13);
                            break;
                        case 4:
                            jeu.loadDialoguesForMap(14);
                            break;
                    }
                    break;
                }
            }
            if (isNearVillager) break;
        }


    SDL_Rect rectPlayer = { 
        offsetX + ply.getX() * currentSpriteSize, 
        offsetY + ply.getY() * currentSpriteSize, 
        currentSpriteSize, 
        currentSpriteSize 
    };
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
        int coreX = offsetX + 35 + i * (currentSpriteSize + 10); // Position en haut à gauche
        int coreY = offsetY + 35; 
        im_heartp.draw(renderer, coreX, coreY, currentSpriteSize, currentSpriteSize);
    }

    // Afficher les coeurs perdus
    for (int i = playerLives; i < 3 /*jeu.getConstPly().getMaxVies()*/; ++i) {
        int coreX = offsetX + 35 + i * (currentSpriteSize + 10); // Position en haut à gauche
        int coreY = offsetY + 35; 
        im_heartd.draw(renderer, coreX, coreY, currentSpriteSize, currentSpriteSize);
    }


    // Render les mobs
    if (jeu.getIndex() == 4){
        SDL_Rect rectknight = { offsetX + knight.getX() * currentSpriteSize, offsetY + knight.getY() * currentSpriteSize, currentSpriteSize, currentSpriteSize };
        SDL_RenderCopy(renderer, im_knight.getTexture(), nullptr, &rectknight);

        SDL_Rect rectSkeleton = { offsetX + skeleton.getX() * currentSpriteSize, offsetY + skeleton.getY() * currentSpriteSize, currentSpriteSize, currentSpriteSize };
        SDL_RenderCopy(renderer, im_skeleton.getTexture(), nullptr, &rectSkeleton);

        SDL_Rect rectMonster = { offsetX + monster.getX() * currentSpriteSize, offsetY + monster.getY() * currentSpriteSize, currentSpriteSize, currentSpriteSize };
        SDL_RenderCopy(renderer, im_monster.getTexture(), nullptr, &rectMonster);
    }

    if (jeu.getIndex() == 9){
        
        if (!jeu.getBossDefeated(jeu.getConstBossFinal())){
            SDL_Rect rectMonsterFinal1 = { offsetX + monsterFinal1.getX() * currentSpriteSize, offsetY + monsterFinal1.getY() * currentSpriteSize, currentSpriteSize, currentSpriteSize };
            SDL_RenderCopy(renderer, im_monsterFinal1.getTexture(), nullptr, &rectMonsterFinal1);

            if (jeu.getFinalPhase()>1){
                SDL_Rect rectMonsterFinal2 = { offsetX + monsterFinal2.getX() * currentSpriteSize, offsetY + monsterFinal2.getY() * currentSpriteSize, currentSpriteSize, currentSpriteSize };
                SDL_RenderCopy(renderer, im_monsterFinal2.getTexture(), nullptr, &rectMonsterFinal2);
            }

            if (jeu.getFinalPhase()>2){
                SDL_Rect rectMonsterFinal3 = { offsetX + monsterFinal3.getX() * currentSpriteSize, offsetY + monsterFinal3.getY() * currentSpriteSize, currentSpriteSize, currentSpriteSize };
                SDL_RenderCopy(renderer, im_monsterFinal3.getTexture(), nullptr, &rectMonsterFinal3);
            }
        }
    }


    // DIALOGUEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEE
    if (jeu.getDialogue().getDialogueCount() > 0) {
        // Calculer la position du dialogue en fonction de la taille de la fenêtre
        SDL_Rect rectDialogue = {
            offsetX + (dimx - (dimx - 100)) / 2, 
            offsetY + dimy - 140, 
            dimx - 100, 
            100
        };
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); 
        SDL_RenderFillRect(renderer, &rectDialogue);

        std::string dialogueText = jeu.getDialogue().getDialogue(0);

        if (font) {
            SDL_Color textColor = {255, 255, 255};
            size_t maxWidth = 75;
            std::string line1, line2;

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
                SDL_Rect textRect1 = {
                    offsetX + (dimx - textSurface1->w) / 2, 
                    offsetY + dimy - 130, 
                    textSurface1->w, 
                    textSurface1->h
                };
                SDL_RenderCopy(renderer, textTexture1, nullptr, &textRect1);

                SDL_FreeSurface(textSurface1);
                SDL_DestroyTexture(textTexture1);
            }

            if (!line2.empty()) {
                SDL_Surface *textSurface2 = TTF_RenderUTF8_Blended(font, line2.c_str(), textColor);
                if (textSurface2) {
                    SDL_Texture *textTexture2 = SDL_CreateTextureFromSurface(renderer, textSurface2);
                    SDL_Rect textRect2 = {
                        offsetX + (dimx - textSurface2->w) / 2, 
                        offsetY + dimy - 100, 
                        textSurface2->w, 
                        textSurface2->h
                    };
                    SDL_RenderCopy(renderer, textTexture2, nullptr, &textRect2);

                    SDL_FreeSurface(textSurface2);
                    SDL_DestroyTexture(textTexture2);
                }
            }
        }
    }
    // FIN  DIALOGUEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEE


    SDL_Rect rectGuide = { 
        offsetX + guide.getX() * currentSpriteSize, 
        offsetY + guide.getY() * currentSpriteSize, 
        currentSpriteSize, 
        currentSpriteSize 
    };

    if(jeu.getGuideExit() == false){
        if (jeu.getIndex() < 8 || (jeu.getBossDefeated(jeu.getConstBossFinal()))) {
            SDL_RenderCopy(renderer, im_guideb.getTexture(), nullptr, &rectGuide);
        } 
        else if (jeu.getIndex() <10) {
            SDL_RenderCopy(renderer, im_guidem.getTexture(), nullptr, &rectGuide);
        }
    }
    // Afficher les coeurs du boss

    int coreBoss = jeu.getConstBossColere().getLife();
    int allCoreBoss = jeu.getConstBossColere().getMaxLife();
    if (jeu.getIndex()==6){
        for (int i = 0; i < coreBoss; ++i) {
            im_heartb.draw(renderer, windowWidth - (i + 1) * (currentSpriteSize + 10) - 50, 55, currentSpriteSize, currentSpriteSize);
        }
    }
    // Afficher les coeurs perdus du boss
    for (int i = coreBoss; i < allCoreBoss; ++i) {
        im_heartd.draw(renderer, windowWidth - (i + 1) * (currentSpriteSize + 10) - 50, 35, currentSpriteSize, currentSpriteSize);
    }

}

void SDLGame::sdlMenu() 
{
    bool inMenu = true;
    bool inTutorial = false; // Flag pour savoir si on est dans le tutoriel
    SDL_Event events;

    SDLSprite im_menu;
    SDLSprite im_tutorial;
    im_menu.loadFromFile("menu.png", renderer);
    im_tutorial.loadFromFile("tuto.png", renderer);

    while (inMenu)
    {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Obtenir la taille actuelle de la fenêtre
        int windowWidth, windowHeight;
        SDL_GetWindowSize(window, &windowWidth, &windowHeight);

        if (inTutorial)
        {
            // Calculer la position pour centrer le tutoriel
            int tutorialWidth = 960;
            int tutorialHeight = 640;
            int posX = (windowWidth - tutorialWidth) / 2;
            int posY = (windowHeight - tutorialHeight) / 2;
            SDL_Rect rectTutorial = {posX, posY, tutorialWidth, tutorialHeight};
            SDL_RenderCopy(renderer, im_tutorial.getTexture(), nullptr, &rectTutorial);
        }
        else
        {
            // Calculer la position pour centrer le menu
            int menuWidth = 960;
            int menuHeight = 640;
            int posX = (windowWidth - menuWidth) / 2;
            int posY = (windowHeight - menuHeight) / 2;
            SDL_Rect rectMenu = {posX, posY, menuWidth, menuHeight};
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
                    // Lancer le jeu depuis le menu principal ou tutoriel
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
                case SDLK_F11:
                    // Bascule entre plein écran et fenêtré
                    if (SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN_DESKTOP) {
                        SDL_SetWindowFullscreen(window, 0);
                    } else {
                        SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN_DESKTOP);
                    }
                    // Afficher la taille de la fenêtre
                    int w, h;
                    SDL_GetWindowSize(window, &w, &h);
                    cout << "Taille de la fenêtre : " << w << "x" << h << endl;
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
    cout << "---------- Début des tests de régression pour SDLGame ----------" << endl;
    
    // Test 1: Initialisation
    cout << "Test 1: Initialisation..." << endl;
    SDLGame testJeu;
    assert(testJeu.window != nullptr);
    assert(testJeu.renderer != nullptr);
    assert(testJeu.font != nullptr);
    cout << "Test 1 réussi" << endl;

    // Test 2: Affichage
    cout << "Test 2: Affichage..." << endl;
    testJeu.sdlDisplay();
    cout << "Test 2 réussi" << endl;

    // Test 3: Menu
    cout << "Test 3: Menu..." << endl;
    testJeu.sdlMenu();
    cout << "Test 3 réussi" << endl;

    // Test 4: Gestion des événements
    cout << "Test 4: Gestion des événements..." << endl;
    cout << "Appuyez sur une touche pour continuer..." << endl;
    SDL_Event event;
    event.type = SDL_QUIT;
    SDL_PushEvent(&event);
    testJeu.sdlLoop();
    cout << "Test 4 réussi" << endl;

    // Test 5: Nettoyage des sprites
    cout << "Test 5: Nettoyage des sprites..." << endl;
    testJeu.cleanSprites();
    cout << "Test 5 réussi" << endl;

    cout << "---------- Tous les tests de régression ont réussi ----------" << endl;
}



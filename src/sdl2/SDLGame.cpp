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
    // Retour du temps en secondes
    return float(SDL_GetTicks()) / CLOCKS_PER_SEC; // conversion des ms en secondes en divisant par 1000
}

// taille des sprites en fonction de la fenêtre
int calculateSpriteSize(int windowWidth, int windowHeight, int mapWidth, int mapHeight) {
    // Calcul de la taille des sprites en fonction de la fenêtre
    int spriteSizeX = windowWidth / mapWidth;
    int spriteSizeY = windowHeight / mapHeight;
    return min(spriteSizeX, spriteSizeY);
}

// ============= CLASS SDLJEU =============== //

// stocke les sprites des objets
vector<SDLSprite> im_objets;

Mix_Chunk* sound = nullptr; // Déclaration du son

SDLGame::SDLGame() : jeu()
{
    // Initialisation de la SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        cout << "Erreur lors de l'initialisation de la SDL : " << SDL_GetError() << endl;
        // Quitter SDL   
        SDL_Quit();
        exit(1);
    }

    if (TTF_Init() != 0)
    {
        cout << "Erreur lors de l'initialisation de la SDL_ttf : " << TTF_GetError() << endl;
        // Quitter SDL
        SDL_Quit();
        exit(1);
    }

    // Initialisation de SDL_image
    int imgFlags = IMG_INIT_PNG | IMG_INIT_JPG;
    if (!(IMG_Init(imgFlags) & imgFlags))
    {
        cout << "SDL_image could not initialize! SDL_image Error: " << IMG_GetError() << endl;
        // Quitter SDL
        SDL_Quit();
        exit(1);
    }

    // Initialisation du système audio
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        cout << "Erreur lors de l'initialisation de SDL_mixer : " << Mix_GetError() << endl;
        SDL_Quit();
        exit(1);
    }

    // récupération des dimensions de la carte active
    int dimx, dimy;
    dimx = jeu.getActive().getDimX();
    dimy = jeu.getActive().getDimY();
    dimx = dimx * SPRITE_SIZE;
    dimy = dimy * SPRITE_SIZE;

    // Création de la fenêtre
    window = SDL_CreateWindow("Vice", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 960, 640, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (window == nullptr)
    {
        cout << "Erreur lors de la creation de la fenetre : " << SDL_GetError() << endl;
        SDL_Quit();
        exit(1);
    }

    // Définition de l'icône de la fenêtre
    SDL_Surface* iconSurface = IMG_Load("assets/icon.png"); // Cherche dans le dossier assets
    if (iconSurface == nullptr) {
        iconSurface = IMG_Load("icon.png"); // Fallback: cherche dans le dossier racine
    }
    if (iconSurface != nullptr) {
        SDL_SetWindowIcon(window, iconSurface);
        SDL_FreeSurface(iconSurface); // Libérer la surface après utilisation
    } else {
        cout << "Attention: Impossible de charger l'icône (cherché dans assets/ et racine) : " << IMG_GetError() << endl;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    //  CHARGEMENT DES IMAGES

    im_player.loadFromFile("player.png", renderer); // joueur
    im_trap.loadFromFile("TRAP.png", renderer); // piège
    im_warning.loadFromFile("WARNING.png", renderer); // warning
    im_crane.loadFromFile("CRANE.png", renderer); // crane
    im_crane_r.loadFromFile("CRANER.png", renderer); // crane rouge
    im_door.loadFromFile("DOOR.png", renderer); // porte


    // Map gourmandise paresse
    im_panda.loadFromFile("panda.png", renderer); // panda


    // Map labyrinthe
    im_miror.loadFromFile("vin.png", renderer); // vin
    im_piece.loadFromFile("miror.png", renderer); // miroir
    im_vin.loadFromFile("piece.png", renderer); // pièce
    im_knight.loadFromFile("boss1.png", renderer); // chevalier 1
    im_skeleton.loadFromFile("andrew.png", renderer); // chevalier doré
    im_monster.loadFromFile("monster.png", renderer); // monstre

    // Map village
    im_arbalet.loadFromFile("arbalet.png", renderer); // arbalètier
    im_arch.loadFromFile("arch.png", renderer); // archer
    im_cavalier.loadFromFile("cavalier.png", renderer); // chevalier
    im_farmer.loadFromFile("farmer.png", renderer); // fermier

    // Map boss final
    im_monsterFinal1.loadFromFile("monster_final.png", renderer); // monstre final 1
    im_monsterFinal2.loadFromFile("monster_final.png", renderer); // monstre final 2
    im_monsterFinal3.loadFromFile("monster_final.png", renderer); // monstre final 3

    // chargement des images du guide
    im_guideb.loadFromFile("guideb.png", renderer); // guide bon
    im_guidem.loadFromFile("guidem.png", renderer); // guide mauvais

    // Chargement des images des coeurs
    im_heartb.loadFromFile("heartb.png", renderer); // coeur bleu
    im_heartd.loadFromFile("heartd.png", renderer); // coeur rouge
    im_heartp.loadFromFile("heartp.png", renderer); // coeur violet

    
    

    // Chargement de la police pour les dialogues
    font = TTF_OpenFont("assets/DejaVuSansCondensed.ttf", 24); // cherche dans le dossier assets
    if (font == nullptr) {
        font = TTF_OpenFont("DejaVuSansCondensed.ttf", 24); // cherche dans le dossier racine si pas trouvé dans assets
    }

    if (font == nullptr) {
        //erreur si pas trouvé
        cout << "Failed to load font! SDL_TTF Error: " << TTF_GetError() << endl;
        SDL_Quit();
        exit(1);
    }

    // Chargement du son Mort.wav
    sound = Mix_LoadWAV("assets/son/Mort.wav");
    if (sound == nullptr) {
        cout << "Erreur lors du chargement du son : " << Mix_GetError() << endl;
        SDL_Quit();
        exit(1);
    }
}

SDLGame::~SDLGame() {
    // Nettoyage des sprites
    cleanSprites(); 

    // Nettoyage de la police
    if (font) {
        TTF_CloseFont(font);
        font = nullptr;
    }

    // Nettoyage du renderer
    if (renderer) {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }

    // Nettoyage de la fenêtre
    if (window) {
        SDL_DestroyWindow(window);
        window = nullptr;
    }

    // Nettoyage
    TTF_Quit(); // nettoyage de la police
    IMG_Quit(); // nettoyage de SDL_image
    SDL_Quit(); // nettoyage de SDL

    if (sound) {
        Mix_FreeChunk(sound); // Libère le son
        sound = nullptr;
    }
}

void SDLGame::cleanSprites() {

    // NETTOYAGE DES SPRITES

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
    const Map &map = jeu.getActive();
    const Player &ply = jeu.getConstPly();

    // Affichage des animations

    if (jeu.getGameFinished()) {
        // Charger les animations une seule fois
        if (!animationsLoaded) {
            creditSprite.loadAnimation("assets/credits_frames", renderer);
            idle_pandaSprite.loadAnimation("assets/idle_panda_frames", renderer);
            animationsLoaded = true;
            animationCreditsFinished = false;
        }

        // Obtenir la taille de la fenêtre
        int windowWidth, windowHeight;
        SDL_GetWindowSize(window, &windowWidth, &windowHeight);

        // Si les crédits ne sont pas terminés, les afficher
        if (!animationCreditsFinished) {
            creditSprite.updateAnimation();
            creditSprite.drawAnimation(renderer, 0, 0, windowWidth, windowHeight);
            
            // Vérifier si c'est la dernière frame des crédits
            if (creditSprite.getCurrentFrame() == creditSprite.getAnimationFrames().size() - 1) {
                animationCreditsFinished = true;
            }
        } else {
            // Une fois les crédits terminés, afficher le panda en boucle
            idle_pandaSprite.updateAnimation();
            idle_pandaSprite.drawAnimation(renderer, windowWidth/2 - 100, windowHeight/2 - 100, 200, 200);
        }
        
        // S'assurer que le rendu est effectué
        SDL_RenderPresent(renderer);
        return;
    }

    // fond selon la carte
    int mapID = jeu.getActive().getIdentifiant();
    switch (mapID) {
        case 4:
        case 11:
            SDL_SetRenderDrawColor(renderer, 135, 133, 121, 255); // musée et zone de fin
            break;
        case 7:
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

    // chemin de l'image de fond en fonction de la carte
    string backgroundImagePathString;
    
    if (jeu.getBossDefeated(jeu.getConstBossFinal()) && mapID == 10) {
        // si le boss final est vaincu, on affiche l'image de la carte 10
        backgroundImagePathString = "map10_win.png";
    }
    else if (jeu.getBossDefeated(jeu.getConstBossColere()) && mapID == 7) {
        // si le boss colère est vaincu, on affiche l'image de la carte 7
        backgroundImagePathString = "map7_win.png";
    }
    
    else {
        // si aucun boss n'est vaincu, on affiche l'image à l'ID de la carte normalement
        backgroundImagePathString = "map" + to_string(mapID) + ".png";  
    }

    // chemin de l'image de fond en fonction de la carte
    const char* backgroundImagePath = backgroundImagePathString.c_str();
    im_background.loadFromFile(backgroundImagePath, renderer);
    
    // affiche l'image de fond
    SDL_RenderCopy(renderer, im_background.getTexture(), nullptr, &rectBackground);


    // initialisation du type d'objet   
    int currentSelection = 1;

    // boucle pour afficher les objets en parcourant toutes les cases de la carte
    for (int x = 0; x < map.getDimX(); ++x){
        for (int y = 0; y < map.getDimY(); ++y){
            if (map.getXY(x, y) == 'X') // si l'objet est un piège, on affiche l'image du piège
            im_trap.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
            else if (map.getXY(x, y) == '!') // image du warning
            im_warning.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
            else if (map.getXY(x, y) == 'S'){ // image du crane
                if (jeu.getIndex() <8){ // crane normal si avant la phase 8
                    im_crane.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
                }
                else{ // crane rouge sinon
                    im_crane_r.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
                }
            }
            else if (map.getXY(x, y) == '|') // image de la porte
            im_door.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
            else if (map.getXY(x, y) == 'V' && jeu.getIndex() == 2) // image du panda
            im_panda.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
            else if (map.getXY(x, y) == 'o') { // image de l'objet
                pair<int, int> position = {x, y};
                // si l'objet n'est pas encore pris en compte, on l'ajoute à la liste des objets
                if (objectSelections.find(position) == objectSelections.end()) {
                    // ajoute l'objet à la liste des objets
                    objectSelections[position] = currentSelection;
                    currentSelection++;
                    if (currentSelection > 3) currentSelection = 1; // limite à 3 draw différents
                }
                // récupère un objet de la liste
                int selection = objectSelections[position];
            
                // affiche une image différente en fonction de l'objet
                switch (selection) {
                    case 1: // miroir
                        im_miror.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
                        break;
                    case 2: // pièce
                        im_piece.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
                        break;
                    case 3: // vin
                        im_vin.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
                        break;
                }
                // ajoute l'objet à la liste des objets déja choisis
                collectedObjects.insert(position);
            }
            else if (map.getXY(x, y) == 'V') { // image de villageois
                pair<int, int> position = {x, y};
                
                // même fonctionnement que pour les objets
                if (villagerSelections.find(position) == villagerSelections.end()) {
                    villagerSelections[position] = currentSelection;
                    currentSelection++;
                    if (currentSelection > 4) currentSelection = 1; // limite à 4 draw différents
                }

                int selection = villagerSelections[position];

                switch (selection) {
                    case 1: // arbalètier
                        im_arbalet.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
                        break;
                    case 2: // archer
                        im_arch.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
                        break;
                    case 3: // chevalier
                        im_cavalier.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
                        break;
                    case 4: // fermier
                        im_farmer.draw(renderer, offsetX + x * currentSpriteSize, offsetY + y * currentSpriteSize, currentSpriteSize, currentSpriteSize);
                        break;
                }
            }
        }                
            
    }
        // ----------------------------------  DIALOGUES DU VILLAGE  ----------------------------------

        // Vérifier si le joueur est dans la case en dessous d'un villageois
        bool isNearVillager = false;
        for (int x = 0; x < map.getDimX(); ++x) {
            for (int y = 0; y < map.getDimY(); ++y) {
                if (map.getXY(x, y) == 'V' && ply.getX() == x && ply.getY() == y+1) {
                    isNearVillager = true;
                    
                    // Déterminer le type de villageois à cette position
                    std::pair<int, int> position = {x, y};
                    int selection = villagerSelections[position];
                    
                    // Charger des dialogues différents selon le type de villageois
                    switch (selection) {
                        case 1: // arbalètier
                            jeu.loadDialoguesForMap(11);
                            break;
                        case 2: // archer
                            jeu.loadDialoguesForMap(12);
                            break;
                        case 3: // chevalier
                            jeu.loadDialoguesForMap(13);
                            break;
                        case 4: // fermier
                            jeu.loadDialoguesForMap(14);
                            break;
                    }
                    break;
                }
            }
            // si le joueur est devant un villageois, on arrête la boucle
            if (isNearVillager) break;
        }



    // ----------------------------------  AFFICHAGE DU JOUEUR  ----------------------------------

    // crée les dimensions du joueur adaptées à la taille de la fenêtre
    SDL_Rect rectPlayer = {
        offsetX + ply.getX() * currentSpriteSize,
        offsetY + ply.getY() * currentSpriteSize,
        currentSpriteSize, 
        currentSpriteSize
    };

    // affiche le joueur
    SDL_RenderCopy(renderer, im_player.getTexture(), nullptr, &rectPlayer);




    // ----------------------------------  AFFICHAGE DU GUIDE  ----------------------------------

    // crée les dimensions du guide adaptées à la taille de la fenêtre
    SDL_Rect rectGuide = { 
        offsetX + guide.getX() * currentSpriteSize, 
        offsetY + guide.getY() * currentSpriteSize, 
        currentSpriteSize, 
        currentSpriteSize 
    };

    // affiche le guide
    if(jeu.getGuideExit() == false){ 
        if (jeu.getIndex() < 8 || (jeu.getBossDefeated(jeu.getConstBossFinal()))) {
            SDL_RenderCopy(renderer, im_guideb.getTexture(), nullptr, &rectGuide);
        } 
        else if (jeu.getIndex() <10) {
            SDL_RenderCopy(renderer, im_guidem.getTexture(), nullptr, &rectGuide);
        }
    }





    // ----------------------------------  AFFICHAGE DES VIES DU JOUEUR  ----------------------------------

    // Nombre de vies du joueur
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




    // ----------------------------------  RENDER DES MOBS  ----------------------------------
    if (jeu.getIndex() == 4){   
        // chevalier
        SDL_Rect rectknight = { offsetX + knight.getX() * currentSpriteSize, offsetY + knight.getY() * currentSpriteSize, currentSpriteSize, currentSpriteSize };
        SDL_RenderCopy(renderer, im_knight.getTexture(), nullptr, &rectknight);

        // squelette
        SDL_Rect rectSkeleton = { offsetX + skeleton.getX() * currentSpriteSize, offsetY + skeleton.getY() * currentSpriteSize, currentSpriteSize, currentSpriteSize };
        SDL_RenderCopy(renderer, im_skeleton.getTexture(), nullptr, &rectSkeleton);

        // monstre
        SDL_Rect rectMonster = { offsetX + monster.getX() * currentSpriteSize, offsetY + monster.getY() * currentSpriteSize, currentSpriteSize, currentSpriteSize };
        SDL_RenderCopy(renderer, im_monster.getTexture(), nullptr, &rectMonster);
    }

    if (jeu.getIndex() == 9){
        // monstres finaux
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



    // ----------------------------------  DIALOGUES  ----------------------------------

    // si il y a des dialogues à afficher
    if (jeu.getDialogue().getDialogueCount() > 0) {
        // Calculer la position du dialogue en fonction de la taille de la fenêtre
        SDL_Rect rectDialogue = {
            offsetX + (dimx - (dimx - 100)) / 2, 
            offsetY + dimy - 140, 
            dimx - 100, 
            100
        };
        // couleur de la fenetre du dialogue
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); 
        // remplit la fenetre du dialogue
        SDL_RenderFillRect(renderer, &rectDialogue);

        // texte du dialogue
        string dialogueText = jeu.getDialogue().getDialogue(0);

        // couleur du texte
        if (font) {
            SDL_Color textColor = {255, 255, 255};
            size_t maxWidth = 75;
            string line1, line2;

            // trouve la position de l'espace dans le texte
            size_t spacePos = dialogueText.find_last_of(' ', maxWidth);
            if (spacePos != string::npos && dialogueText.size() > maxWidth) {
                line1 = dialogueText.substr(0, spacePos);
                line2 = dialogueText.substr(spacePos + 1);
            } else {
                line1 = dialogueText;
            }

            // crée la surface du texte
            SDL_Surface *textSurface1 = TTF_RenderUTF8_Blended(font, line1.c_str(), textColor);
            if (textSurface1) {
                // crée la texture du texte
                SDL_Texture *textTexture1 = SDL_CreateTextureFromSurface(renderer, textSurface1);
                // crée les dimensions de la texture
                SDL_Rect textRect1 = {
                    offsetX + (dimx - textSurface1->w) / 2, 
                    offsetY + dimy - 130, 
                    textSurface1->w, 
                    textSurface1->h
                };
                // affiche la texture
                SDL_RenderCopy(renderer, textTexture1, nullptr, &textRect1);

                // libère la surface
                SDL_FreeSurface(textSurface1);
                // détruit la texture
                SDL_DestroyTexture(textTexture1);
            }

            // si il y a un deuxième texte, on l'affiche
            if (!line2.empty()) {
                // crée la surface du texte
                SDL_Surface *textSurface2 = TTF_RenderUTF8_Blended(font, line2.c_str(), textColor);
                if (textSurface2) {
                    // crée la texture du texte
                    SDL_Texture *textTexture2 = SDL_CreateTextureFromSurface(renderer, textSurface2);
                    SDL_Rect textRect2 = {
                        offsetX + (dimx - textSurface2->w) / 2, 
                        offsetY + dimy - 100, 
                        textSurface2->w, 
                        textSurface2->h
                    };
                    // affiche la texture
                    SDL_RenderCopy(renderer, textTexture2, nullptr, &textRect2);

                    // libère la surface
                    SDL_FreeSurface(textSurface2);
                    // détruit la texture
                    SDL_DestroyTexture(textTexture2);
                }
            }
        }
    }





    // ----------------------------------  AFFICHAGE DES COEURS DU BOSS  ----------------------------------

    // nombre de coeurs du boss
    int coreBoss = jeu.getConstBossColere().getLife();
    // nombre de coeurs max du boss
    int allCoreBoss = jeu.getConstBossColere().getMaxLife();
    if (jeu.getIndex()==6){
        for (int i = 0; i < coreBoss; ++i) {
            im_heartb.draw(renderer, windowWidth - (i + 1) * (currentSpriteSize + 10) - 50, 55, currentSpriteSize, currentSpriteSize);
        }
    }
    // affiche les coeurs perdus du boss
    for (int i = coreBoss; i < allCoreBoss; ++i) {
        im_heartd.draw(renderer, windowWidth - (i + 1) * (currentSpriteSize + 10) - 50, 35, currentSpriteSize, currentSpriteSize);
    }

    if (mapID == 11 && !Mix_Playing(-1)) { // Vérifie si le joueur est sur la carte 11 et si le son n'est pas déjà joué
        Mix_PlayChannel(-1, sound, 0); // Joue le son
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

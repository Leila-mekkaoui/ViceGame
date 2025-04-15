#include "Game.h"
#include <iostream>
#include <ctime>
using namespace std;

Game::Game() : dialogue() {
    reset();
    loadDialoguesForMap(mapIndex); // Charge les dialogues pour la carte initiale
}

void Game::setQuit(bool p){
    quit = p;
}

bool Game::getQuit() const{
    return quit;
}

bool Game::keyboardAction(const char key)
{
    Map& activeMap = maps[mapIndex];  // carte active

    switch (key) // zqsd pour se déplacer, x pour quitter
    {
    case 'q':
        ply.left(activeMap);
        
        break;
    case 'd':
        ply.right(activeMap);
        
        break;
    case 'z':
        ply.up(activeMap);
        break;
    case 's':
        ply.down(activeMap);
        break;
    case 'x':
        setQuit(true);
        break;

    case 'r':
        reset();
        break;
    }
    return true;
}

void Game::reset() {
    ply.reset();
    srand(time(NULL));
    mapIndex = 0;
<<<<<<< Updated upstream
    itemsCollected = 0;
    temp = false;
    guideExit = false;
    bossCleared = false;

    maps.clear();

=======
>>>>>>> Stashed changes
    int numberOfMaps = Map::getNumberOfMaps();
    for (int i = 1; i <= numberOfMaps; ++i) {
        maps.emplace_back(i);
    }

    last_x_ply = ply.getX();
    last_y_ply = ply.getY();
    guide.setX(last_x_ply);
    guide.setY(last_y_ply);

    loadDialoguesForMap(mapIndex);
}

void Game::automaticActions()
{
    time_t current_time = time(NULL);
    Map& map = maps[mapIndex]; // modifier directement la carte active
    if (temp == false) {
        start = current_time;
        temp = true;
    }

    if(mapIndex == 7) {
        
    }
    
    if (mapIndex < 8) {
        guideToPlayer();
    }

    if (mapIndex == 8){
        guideVillager();
    }

    if (mapIndex == 9) {
        guideFinal();
        finalboss(current_time);
        map.finalboss_traps(current_time);
    }

    if (map.isOnDoor(ply.getX(), ply.getY())) {
        ply.teleportToOppositeDoor();  // TP aux bonnes coordonnées
        switchMap();  // Change la carte
        start = current_time;
    }

    else if (map.isOnTrap(ply.getX(), ply.getY()) && (current_time - time_between_life_lose) > 1) {
        ply.setLives(ply.getLives() - 1);
        time_between_life_lose = current_time;
    }
    else if (map.isOnObjet(ply.getX(), ply.getY())) {
        cout << "Objet récupéré !" << endl;
        map.setSpace(ply.getX(), ply.getY()); // Remplace l'objet par un espace vide
        itemsCollected++; // Incrémente le compteur d'objets récupérés
    }

    playerLifeManagement();

    if (mapIndex == 2) {
        map.Level1(start);
    }
    else if (mapIndex == 4) {
        static bool sbireInit = false;

        if (!sbireInit) {
            knight = Mob(8,8);
            skeleton = Mob(10,12);
            sbireInit = true;
        }

        knight.moveAuto(map);
        skeleton.moveAuto(map);
        
        // si le boss touche le joueur
        bool estTouche = false;
        estTouche = estTouche || (knight.getX() == ply.getX() && knight.getY() == ply.getY());
        estTouche = estTouche || (skeleton.getX() == ply.getX() && skeleton.getY() == ply.getY());
        if (estTouche && (current_time - time_between_life_lose) > 1) {
            cout << "Vous avez été touché par le boss !" << endl;
            ply.setLives(ply.getLives() - 1);
            time_between_life_lose = current_time;
        }

        if (itemsCollected == 3) {
            map.setDoor(29, 9);
        }
    }
    else if (mapIndex == 6) {
        Level3(start);
    }

}

void Game::playerLifeManagement() {
   
    if (ply.getLives() <= 0) {
        ply.setIsDead(true);
    }

    if (ply.isDeadPlayer()) {
        mapIndex = 10;
        ply.teleportToOppositeDoor();
        ply.setIsDead(false);
    }
}


void Game::finalboss(time_t start){
    return;
}

void Game::guideToPlayer(){
    if (last_x_ply!=ply.getX() || last_y_ply!=ply.getY()){
        guide.setX(last_x_ply);
        guide.setY(last_y_ply);
        last_x_ply = ply.getX();
        last_y_ply = ply.getY();
    }
}

void Game::guideVillager(){
    static bool guideReplaced = false;
    if(!guideReplaced){
        guide.setX(20);
        guide.setY(18);
        guideReplaced = true;
    }
    
    guide.moveToPosition(maps[mapIndex], 15, 10);
    guide.moveToPosition(maps[mapIndex], 30, 9);

    if (guide.getX() == 30 && guide.getY() == 9) {
        guideExit = true;
    }
}

void Game::guideFinal(){
    guideExit = false;
    static bool guideReplaced = false;
    if(!guideReplaced){
        guide.setX(15);
        guide.setY(10);
        guideReplaced = true;
    }
}

bool Game::getGuideExit() const {
    return guideExit;
}

void Game::Level3(time_t start) {
    static bool bossInitialized = false; // sinn ça l'init plein 
    //ss le static il revient à false à chaque fois

    if (!bossInitialized) {
        setLifeBoss(3); // init la vie du boss une seule fois
        bossInitialized = true;
    }

    Map& activeMap = maps[mapIndex];

    //if (!trapOn){
        activeMap.setTrapLvl3(start, 5);
      //  trapOn = true;
    //}

    if (activeMap.isOnSkelet(ply.getX(), ply.getY())) {
        cout << "dégats mis" << endl;
        activeMap.setSpace(ply.getX(), ply.getY());

        setLifeBoss(getLifeBoss() - 1);
        cout << "Dégat restant : " << getLifeBoss() << endl;

        if (getLifeBoss() <= 0) {
            cout << "nah, i'd win" << endl;
            switchMap();
            setBossDefeated();
        }
    }

    if (getBossDefeated() && !bossCleared) {
        cerr << "Nettoyage du boss niveau 3" << endl;
        activeMap.ClearBossNiveau3();
        bossCleared = true;
    }
}


void Game::loadDialoguesForMap(int mapIndex) {
<<<<<<< Updated upstream
    dialogue.clearDialogues(); // Efface les dialogues précédents

    if (mapIndex == 0) {
        dialogue.addDialogue("Oh tu es réveillé !");
        dialogue.addDialogue("Je me présente, je suis le guide");
        dialogue.addDialogue("Tu es dans un monde de magie et de mystères");
        dialogue.addDialogue("Tu dois te battre contre des monstres et des ennemis pour protéger notre monde du terrible Vice");
        dialogue.addDialogue("Tu es le seul espoir de ce monde, mais je suis là pour t'aider");
        dialogue.addDialogue("Je vais te montrer le chemin et à chaque Boss vaincu, je capturerai le vice en moi");
    } else if (mapIndex == 1) {
        dialogue.addDialogue("Dès que tu passeras la prochaine porte le Gourmand Paresseux activera ses pièges ");
        dialogue.addDialogue("Dès que la porte apparaîtra passe vite et je capturerai le vice en moi");
    } else if (mapIndex == 3) {
        dialogue.addDialogue("Bien joué, tu as vaincu le Gourmand Paresseux");
        dialogue.addDialogue("Je vais capturer le vice en moi et je vais te montrer le chemin");
        dialogue.addDialogue("Aie... ça me fait mal à la tête de capturer le vice");
        dialogue.addDialogue("Le prochain Boss est le trio de l'avarice, la luxure et l'orgeuil");
        dialogue.addDialogue("Recupérer les 3 objets et grâce à eux je renfermerai le vice en moi");
    } else if (mapIndex == 5) {
        dialogue.addDialogue("Bravo on avance bien dans l'aventure");
        dialogue.addDialogue("Le prochain Boss est le Démon de la colère et de l'orgueil");
        dialogue.addDialogue("J'ai entendu dire qu'il est très puissant, mais si tu réussis à toucher les crânes...");
        dialogue.addDialogue("Des précédents combats, tu lui infligeras des dégats");
    } else if (mapIndex == 7) {
        dialogue.addDialogue("Tu l'as fait, tu as vaincu le Démon de la colère et de l'orgueil");
        dialogue.addDialogue("On a réussi à capturer tout le vice en moi");
        dialogue.addDialogue("J'ai très mal à la tête je pense que je dois me reposer");
        dialogue.addDialogue("Part en direction du village, je te récompenserai");
    } else if (mapIndex == 8) {
        dialogue.addDialogue("AAAAAAAAAAAAAAAAAAAAAAAAAAAH LE VIIIIIICE EST EN MOI");
        dialogue.addDialogue("Je suis le guide mais je suis aussi le VIIIIIIIIIIIIIICEEEEE HAHAHAHAHAHHAHAHAHA");
        dialogue.addDialogue("JE VAIS NOIRCIR CE MONDE DE L'ENFER");
        dialogue.addDialogue("VIENS ME TROUVER SI TU ES LE RÉEL SAUVEUR DE CE MONDE");
    } else if (mapIndex == 9) {
        dialogue.addDialogue("I AM THE GUIDE. BLADE OF VICE. AND I HAVE NEVER KNOWN DEFEAT");
=======
    if (!dialogue.loadFromJson("assets/dialogues/dialogues.json", mapIndex)) { // Chemin corrigé
        std::cerr << "Erreur lors du chargement des dialogues pour la map " << mapIndex << std::endl;
>>>>>>> Stashed changes
    }
}

void Game::switchMap() {
    if (mapIndex < static_cast<int>(maps.size()) - 1) {
        mapIndex++;
        loadDialoguesForMap(mapIndex); // Charge les dialogues pour la nouvelle carte
    }
}


void Game::setLifeBoss(int L) {
    boss.setLife(L);
}
int Game::getLifeBoss() const {
    return boss.getLife();
}
void Game::setBossDefeated() {
    boss.setDefeated(true);
}

bool Game::getBossDefeated() const {
    return boss.isDefeated();
}

Player& Game::getPly(){
    return ply;
}

Map Game::getActive() const
{
    return maps[mapIndex];
}



void Game::testRegressionJeu() {
    cout << "=== Début des tests de régression du jeu ===" << endl;
    Game jeu;

    // Test initialisation
    cout << "Test initialisation : ";
    if (jeu.mapIndex == 7 && !jeu.ply.isDeadPlayer() && jeu.ply.getLives() > 0) {
        cout << "OK" << endl;
    } else {
        cout << "Erreur à l'initialisation" << endl;
    }

    // Test déplacement clavier
    cout << "Test déplacements : ";
    int startX = jeu.ply.getX();
    int startY = jeu.ply.getY();
    jeu.keyboardAction('d');  // droite
    if (jeu.ply.getX() == startX + 1 && jeu.ply.getY() == startY) {
        cout << "OK" << endl;
    } else {
        cout << "Erreur déplacement droite" << endl;
    }

    // Test quitter
    cout << "Test quitter : ";
    jeu.setQuit(false);
    jeu.keyboardAction('x');
    if (jeu.getQuit()) {
        cout << "OK" << endl;
    } else {
        cout << "Erreur quitter" << endl;
    }

    // Test reset
    cout << "Test reset : ";
    jeu.ply.setLives(0);
    jeu.reset();
    if (jeu.ply.getLives() > 0 && jeu.mapIndex == 7) {
        cout << "OK" << endl;
    } else {
        cout << "Erreur reset" << endl;
    }

    // Test perte de vie et mort
    cout << "Test perte de vie et mort : ";
    int vieInit = jeu.ply.getLives();
    cout << vieInit ;
    jeu.ply.setLives(1);
    jeu.playerLifeManagement();
    if (jeu.ply.isDeadPlayer()) {
        cout << "OK" << endl;
    } else {
        cout << "Erreur perte de vie/mort" << endl;
    }

    // Test passage en game over
    cout << "Test passage en game over : ";
    jeu.playerLifeManagement();
    if (jeu.mapIndex == 10) {
        cout << "OK" << endl;
    } else {
        cout << "Erreur game over" << endl;
    }

    // Test dialogues

    cout << "=== Fin des tests de régression ===" << endl;
}

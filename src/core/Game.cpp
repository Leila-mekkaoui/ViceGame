#include "Game.h"
#include <iostream>
#include <ctime>
using namespace std;

Game::Game() : dialogue() {
    reset();
    if (mapIndex==0){
        dialogue.addDialogue("Oh tu es reveillé !");
        dialogue.addDialogue("Je me presente, je suis le guide");
        dialogue.addDialogue("Tu es dans un monde de magie et de mystère");
        dialogue.addDialogue("Tu dois te battre contre des monstres et des ennemis pour proteger notre mondu du terrible Vice");
        dialogue.addDialogue("Tu es le seul espoir de ce monde, mais je suis la pour t'aider");
        dialogue.addDialogue("Je vais te montrer le chemin et à chaque Boss vaincu je capturerai le vice en moi");
    }
    if (mapIndex==1){      
        dialogue.addDialogue("Des que tu passera la prochaine porte Le Gourmand Paresseux activera ces pieges ");
        dialogue.addDialogue("Des que la porte apparetre passe vite et je capturerai le vice en moi");
        
    }
    if (mapIndex==3){       
        dialogue.addDialogue("Bien jouer, tu as vaincu le Gourmand Paresseux");
        dialogue.addDialogue("Je vais capturer le vice en moi et je vais te montrer le chemin");
        dialogue.addDialogue("Aie... sa me fait mal a la tete de capturer le vice");
        dialogue.addDialogue("Le prochain Boss est le trio de l'avarice,la luxure et l'orgeuil");
        dialogue.addDialogue("Recuperer les 3 objets et grace a eux je renfermerai le vice en moi");
        
    }
    if (mapIndex==5){     
        dialogue.addDialogue("Bravo on avance bien dans l'aventure");
        dialogue.addDialogue("Le prochain Boss est le Demon de la colere et de l'orgeuil");
        dialogue.addDialogue("J'ai entendu dire qu'il est tres puissant, mais si tu reussi à toucher les cranes...");
        dialogue.addDialogue("Des precedents combats, tu lui infligeras des degats");
        
    }
    if(mapIndex==7){
        dialogue.addDialogue("Tu l'as fais, tu as vaincu le Demon de la colere et de l'orgeuil");
        dialogue.addDialogue("On a reussi à capturer tout le vice en moi");
        dialogue.addDialogue("J'ai très mal à la tete je pense que je dois me reposer");
        dialogue.addDialogue("Part en direction du village, je te recompensserai");
    }
    if(mapIndex==8){
        dialogue.addDialogue("AAAAAAAAAAAAAAAAAAAAAAAAAAAH LE VIIIIIICE EST EN MOI");
        dialogue.addDialogue("Je suis le guide mais je suis aussi le VIIIIIIIIIIIIIICEEEEE HAHAHAHAHAHHAHAHAHA");
        dialogue.addDialogue("JE VAIS NOIRCIR CE MONDE DE L'ENFER");
        dialogue.addDialogue("VIENS ME TROUVER SI TU ES LE REEL SAUVEUR DE CE MONDE");
    }
    


    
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

void Game::reset(){
    ply.reset();
    srand(time(NULL));
    mapIndex = 0;
    int numberOfMaps = Map::getNumberOfMaps();
    for (int i = 1; i <= numberOfMaps; ++i) {
        maps.emplace_back(i);
    }
}


void Game::automaticActions()
{
    time_t current_time = time(NULL);
    Map& map = maps[mapIndex]; // modifier directement la carte active
    if (temp == false) {
        start = current_time;
        temp = true;
    }
    
    if (mapIndex < 8) {
        guideToPlayer();
    }

    if (mapIndex == 8){
        guideVillager();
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


void Game::guideToPlayer(){
    if (last_x_ply!=ply.getX() || last_y_ply!=ply.getY()){
        guide.setX(last_x_ply);
        guide.setY(last_y_ply);
        last_x_ply = ply.getX();
        last_y_ply = ply.getY();
    }
}

void Game::guideVillager(){
    int x = 15;
    int y = 10;
    static bool guideReplaced = false;
    if(!guideReplaced){
        guide.setX(x);
        guide.setY(y);
        guideReplaced = true;
    }
    guide.moveToPosition(maps[mapIndex], 0, 9);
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

void Game::switchMap()
{
    if (mapIndex < static_cast<int>(maps.size()) - 1) {  
        mapIndex++;
        dialogue.clearDialogues(); // Clear previous dialogues

        // Add dialogues for the new map
        if (mapIndex==0){
            dialogue.addDialogue("Oh tu es reveillé !");
            dialogue.addDialogue("Je me presente, je suis le guide");
            dialogue.addDialogue("Tu es dans un monde de magie et de mystère");
            dialogue.addDialogue("Tu dois te battre contre des monstres et des ennemis pour proteger notre mondu du terrible Vice");
            dialogue.addDialogue("Tu es le seul espoir de ce monde, mais je suis la pour t'aider");
            dialogue.addDialogue("Je vais te montrer le chemin et à chaque Boss vaincu je capturerai le vice en moi");
        }
        if (mapIndex==1){      
            dialogue.addDialogue("Des que tu passera la prochaine porte Le Gourmand Paresseux activera ces pieges ");
            dialogue.addDialogue("Des que la porte apparetre passe vite et je capturerai le vice en moi");
            
        }
        if (mapIndex==3){       
            dialogue.addDialogue("Bien jouer, tu as vaincu le Gourmand Paresseux");
            dialogue.addDialogue("Je vais capturer le vice en moi et je vais te montrer le chemin");
            dialogue.addDialogue("Aie... sa me fait mal a la tete de capturer le vice");
            dialogue.addDialogue("Le prochain Boss est le trio de l'avarice,la luxure et l'orgeuil");
            dialogue.addDialogue("Recuperer les 3 objets et grace a eux je renfermerai le vice en moi");
            
        }
        if (mapIndex==5){     
            dialogue.addDialogue("Bravo on avance bien dans l'aventure");
            dialogue.addDialogue("Le prochain Boss est le Demon de la colere et de l'orgeuil");
            dialogue.addDialogue("J'ai entendu dire qu'il est tres puissant, mais si tu reussi à toucher les cranes...");
            dialogue.addDialogue("Des precedents combats, tu lui infligeras des degats");
            
        }
        if(mapIndex==7){
            dialogue.addDialogue("Tu l'as fais, tu as vaincu le Demon de la colere et de l'orgeuil");
            dialogue.addDialogue("On a reussi à capturer tout le vice en moi");
            dialogue.addDialogue("J'ai très mal à la tete je pense que je dois me reposer");
            dialogue.addDialogue("Part en direction du village, je te recompensserai");
        }
        if(mapIndex==8){
            dialogue.addDialogue("AAAAAAAAAAAAAAAAAAAAAAAAAAAH LE VIIIIIICE EST EN MOI");
            dialogue.addDialogue("Je suis le guide mais je suis aussi le VIIIIIIIIIIIIIICEEEEE HAHAHAHAHAHHAHAHAHA");
            dialogue.addDialogue("JE VAIS NOIRCIR CE MONDE DE L'ENFER");
            dialogue.addDialogue("VIENS ME TROUVER SI TU ES LE REEL SAUVEUR DE CE MONDE");
        }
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
    cout << "----------Début des tests de régression pour Jeu...-----------" << endl;
    Game jeu;

    cout<<"Test du constructeur"<<endl;
    assert(jeu.mapIndex == 0);
    assert(jeu.getPly().getX() == 1);
    assert(jeu.getPly().getY() == 9);
    cout<<"Test du constructeur : OK"<<endl;

    cout<<"Test de setQuit et getQuit"<<endl;
    jeu.setQuit(true);
    assert(jeu.quit == true);
    jeu.setQuit(false);
    assert(jeu.quit == false);
    assert(jeu.getQuit() == jeu.quit);
    cout<<"Test de setQuit et getQuit : OK"<<endl;

    cout<<"Test de switchMap"<<endl;
    jeu.switchMap();
    assert(jeu.mapIndex == 1);
    cout<<"Test de switchMap : OK"<<endl;

    cout<<"Test de keyboardAction"<<endl;
    jeu.keyboardAction('d');
    assert(jeu.getPly().getX() == 2);
    jeu.keyboardAction('q');
    assert(jeu.getPly().getX() == 1);
    jeu.keyboardAction('z');
    assert(jeu.getPly().getY() == 8);
    jeu.keyboardAction('s');
    assert(jeu.getPly().getY() == 9 );

    jeu.keyboardAction('x');
    assert(jeu.getQuit() == true);
    cout<<"Test de keyboardAction : OK"<<endl;

    cout<<"Test de automaticActions"<<endl;
    jeu.automaticActions();
    cout<<"Test de automaticActions : OK"<<endl;


    cout << "-------------Fin des tests de régression pour Jeu-------------" << endl;
}
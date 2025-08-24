#include "Game.h"
#include <iostream>
#include <ctime>
using namespace std;

// constructeur de la classe Game
Game::Game() : dialogue() {
    reset();
    loadDialoguesForMap(mapIndex); // Charge les dialogues pour la carte initiale
}

// setteur de la variable quit
void Game::setQuit(bool p){
    quit = p;
}

// accesseur de la variable quit
bool Game::getQuit() const{
    return quit;
}

// action clavier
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

// actions automatiques
void Game::automaticActions()
{
    // initialisation du temps
    time_t current_time = time(NULL);

    // accès à la map active
    Map& map = maps[mapIndex];

    // initialisation de start
    if (temp == false) {
        start = current_time;
        temp = true;
    }

    // si le joueur est sur une porte, on change de map et replace le joueur a la bonne position (priorité sur le déplacement du guide)
    if (map.isOnDoor(ply.getX(), ply.getY())) {
        bool guideOnDoor = true;
        
        ply.teleportToOppositeDoor();  // TP aux bonnes coordonnées AVANT de positionner le guide
        switchMap();  // Change la carte
        
        // Si le guide était sur une porte aussi, le téléporter de manière similaire au joueur
        if (guideOnDoor) {
            // Téléporter le guide selon la même logique que le joueur
            if (ply.getY() < 10) {
                guide.setX(ply.getX());
                guide.setY(ply.getY() + 1); // guide au-dessus du joueur
            } else {
                guide.setX(1);
                guide.setY(ply.getY() - 1);
            }
        }
        
        // Mettre à jour les dernières positions
        last_x_ply = ply.getX();
        last_y_ply = ply.getY();
        
        start = current_time; // remet le temps à 0
        return; // sortir de la fonction pour éviter les autres actions ce tour-ci
    }

    // déplacement du guide (seulement si pas de téléportation)
    if (mapIndex < 8) {
        guideToPlayer();
    }

    // si le joueur est sur un piège et qu'il n'a pas perdu de vie depuis 1 seconde, on lui retire une vie
    if (map.isOnTrap(ply.getX(), ply.getY()) && (current_time - time_between_life_lose) > 1) {
        looseLife();
        time_between_life_lose = current_time; // remet le timer de perte de vie à 0
    }
    // si le joueur est sur un objet, on le récupère et on incrémente le compteur d'objets récupérés
    else if (map.isOnObjet(ply.getX(), ply.getY())) {
        map.setSpace(ply.getX(), ply.getY()); // Remplace l'objet par un espace vide
        itemsCollected++; // Incrémente le compteur d'objets récupérés
    }

    // gestion de la vie du joueur  
    playerLifeManagement();

    // niveau 1
    if (mapIndex == 2) {
        map.Level1(start);
    }
    // niveau 2
    else if (mapIndex == 4) {
        Level2(current_time, map);
    }
    // niveau 3
    else if (mapIndex == 6) {
        Level3(start, map);
    }
    // deplacement du guide changé dans le village
    else if (mapIndex == 8){
        guideVillage();
    }
    // niveau final
    else if (mapIndex == 9) {
        final(start, current_time, map);
    }
    // vérification si le jeu est terminé
    if (mapIndex == 9){
        isGameFinished();
    }

    // si le jeu est terminé, on effectue les actions finales
    if(getGameFinished()){
        endGame();
    }
}

//---------------------RESET DU JEU-----------------------



// réinitialisation du jeu
void Game::reset() {
    ply.reset(); // réinitialisation du joueur
    srand(time(NULL)); // initialisation du générateur de nombres aléatoires
    mapIndex = 0; // remet la map à la map 8
    itemsCollected = 0; // remet le compteur d'objets récupérés à 0
    final_phase = 1; // remet la phase finale à 1
    nb_skull_final = 0; // remet le compteur de crânes à 0
    guideExit = false;
    bossFinalCleared = false;
    bossColereCleared = false;
    temp = false;

    // nettoyage de la liste des maps
    maps.clear();

    // initialisation des maps
    int numberOfMaps = Map::getNumberOfMaps();
    for (int i = 1; i <= numberOfMaps; ++i) {
        maps.emplace_back(i);
    }

    // initialisation des variables de position pour le guide 
    last_x_ply = ply.getX();
    last_y_ply = ply.getY();
    // guide.setX(last_x_ply);
    // guide.setY(last_y_ply);

    // chargement des dialogues pour la map active
    loadDialoguesForMap(mapIndex);
}

// accesseur du joueur
Player& Game::getPly(){
    return ply;
}

// accesseur de la map active
Map Game::getActive() const
{
    return maps[mapIndex];
}

// gestion de la vie du joueur
void Game::playerLifeManagement() {
    // si le joueur a perdu toutes ses vies et qu'il n'est pas mort, on le tue et on le tp a la map game over
    if (ply.getLives() <= 0 && !ply.isDeadPlayer()) {
        ply.setIsDead(true);
        mapIndex = 10; 
        ply.teleportToOppositeDoor();
    }
    // si le joueur est mort et qu'il a encore des vies, on le réinitialise et on le tue
    if (ply.isDeadPlayer() && ply.getLives() > 0) {

        mapIndex = 10;
        ply.reset();
        ply.setIsDead(false);
    }
}


//---------------------Niveau Final-----------------------

void Game::final(time_t start, time_t current_time, Map& map){
    // initialisation des monstres et du boss final
    if (!mobPresent) {
        guideExit = false;
        monsterFinal1 = Mob(20, 5);
        monsterFinal2 = Mob(10, 5);
        monsterFinal3 = Mob(15, 15);
        setLifeBoss(boss_final, 3);
        nb_skull_final = final_phase;
        guide.setX(15);
        guide.setY(10);
        mobPresent = true;
    }

    // si la phase a changé, on réinitialise les positions des monstres
    if (final_phase_added == true){
        final_phase_added = false;
        map.setSkullFinalAdded(false);
        monsterFinal1.setX(20);
        monsterFinal1.setY(5);
        monsterFinal2.setX(10);
        monsterFinal2.setY(5);
        monsterFinal3.setX(15);
        monsterFinal3.setY(15);
    }

    // si le boss final n'est pas vaincu, on place les monstres et le boss final sur la map
    if (!getBossDefeated(boss_final)){
        // placement des pièges et des crânes
        map.finalboss_traps(start, final_phase);
        // déplacement des monstres
        monsterFinal1.moveToPlayer(map, ply, monsterFinal2, monsterFinal3);
        monsterFinal2.moveToPlayer(map, ply, monsterFinal1, monsterFinal3);
        monsterFinal3.moveToPlayer(map, ply, monsterFinal1, monsterFinal2);

        // vérification si le joueur est touché par un monstre
        bool estTouche = false;
        estTouche = estTouche || (monsterFinal1.getX() == ply.getX() && monsterFinal1.getY() == ply.getY());
        if (final_phase>1){ // si la phase est supérieure à 1, le monstre 2 fait des dégats
            estTouche = estTouche || (monsterFinal2.getX() == ply.getX() && monsterFinal2.getY() == ply.getY());
        }
        if (final_phase>2){ // si la phase est supérieure à 2, le monstre 3 fait des dégats
            estTouche = estTouche || (monsterFinal3.getX() == ply.getX() && monsterFinal3.getY() == ply.getY());
        }
        // si le joueur est touché par un monstre et qu'il n'a pas perdu de vie depuis 1 seconde, on lui retire une vie
        if (estTouche && (current_time - time_between_life_lose) > 1) {
            looseLife();
            time_between_life_lose = current_time;
        }
    }
    
    // si le joueur est sur un crâne
    if (map.isOnSkull(ply.getX(), ply.getY())) {
        map.setSpace(ply.getX(), ply.getY()); // on remplace le crâne par un espace vide
        nb_skull_final--; // on décrémente le compteur de crânes
        if (nb_skull_final == 0) { // si le compteur de crânes est 0, on retire une vie au boss final
            setLifeBoss(boss_final, getLifeBoss(boss_final) - 1);
            final_phase++; // on incrémente la phase
            nb_skull_final = final_phase; // on remet le compteur de crânes à 2 en phase 2 etc
            final_phase_added = true;
        }
        if (getLifeBoss(boss_final) <= 0) { // si la vie du boss final est 0, il est vaincu
            setBossDefeated(boss_final);
        }
    }
    if (getBossDefeated(boss_final) && !bossFinalCleared) { // si le boss final est vaincu et qu'il n'est pas nettoyé, on nettoie la map et on change de map
        map.ClearBossFinal();
        bossFinalCleared = true;
        loadDialoguesForMap(10);
    }
}



//---------------------MOUVEMENT DU GUIDE EN FCT DE LA SITUATION-----------------------

// déplacement du guide en fonction de la position du joueur
void Game::guideToPlayer(){ 
    if (mapIndex == 0 && ply.getX() < 4) 
        {
            guide.setX(3); // placement du guide a la position 3, 10
            guide.setY(9);
        }
                else if (last_x_ply!=ply.getX() || last_y_ply!=ply.getY()){// si la position du joueur a changé
                    // while(guide.getX() != last_x_ply || guide.getY() != last_y_ply){
                    //     guide.moveToPosition(maps[mapIndex], last_x_ply, last_y_ply);
                    // } //j'azrrive pas à faire se déplacer le guide progressivement
                    guide.setX(last_x_ply); // deplacement du guide a la dernière position du joueur
                    guide.setY(last_y_ply);

                }
    last_x_ply = ply.getX(); // mise à jour de la dernière position du joueur
    last_y_ply = ply.getY();

}


// déplacement du guide dans le village
void Game::guideVillage(){
    if(!mobPresent){
        guide.setX(20); // placement du guide a la position 20, 18
        guide.setY(18);
        mobPresent = true;
    }
    
    guide.moveToPosition(maps[mapIndex], 14, 9); // déplacement du guide a la position 14, 9
    guide.moveToPosition(maps[mapIndex], 30, 7); // déplacement du guide a la position 30, 7

    if (guide.getX() == 30) { // si le guide est sorti par la porte, on le sort de la map
        guideExit = true;
    }
}

// accesseur de la variable guideExit
bool Game::getGuideExit() const {
    return guideExit;
}

// fonction pour retirer une vie au joueur
void Game::looseLife(){
    ply.decreaseLife();
}

// niveau 2
void Game::Level2(time_t current_time, Map& map) {
    if (!mobPresent) {
        knight = Mob(5,5); // initialisation des monstres
        skeleton = Mob(10,15);
        monster = Mob(20, 5);
        mobPresent = true;
    }

    knight.moveAuto(map); // déplacement des monstres
    skeleton.moveAuto(map);
    monster.moveAuto(map);
    
    // si le boss touche le joueur
    bool estTouche = false;
    estTouche = estTouche || (knight.getX() == ply.getX() && knight.getY() == ply.getY());
    estTouche = estTouche || (skeleton.getX() == ply.getX() && skeleton.getY() == ply.getY());
    estTouche = estTouche || (monster.getX() == ply.getX() && monster.getY() == ply.getY());
    if (estTouche && (current_time - time_between_life_lose) > 1) {
        looseLife();
        time_between_life_lose = current_time;
    }

    if (itemsCollected == 3) { // si le joueur a récupéré 3 objets, on ouvre la porte
        map.setDoor(29, 9);
    }
}

//---------------------Boss Colere-----------------------
void Game::Level3(time_t start, Map &map) {

    if (!mobPresent) {
        setLifeBoss(boss_colere, 3); // init la vie du boss une seule fois
        mobPresent = true;
    }


    if (!getBossDefeated(boss_colere)){
        map.setTrapLvl3(start); // placement des pièges et des crânes
    }

    if (map.isOnSkull(ply.getX(), ply.getY())) { // si le joueur est sur un crâne

        map.setSpace(ply.getX(), ply.getY()); // on remplace le crâne par un espace vide

        setLifeBoss(boss_colere, getLifeBoss(boss_colere) - 1); // on retire une vie au boss

        if (getLifeBoss(boss_colere) <= 0) { // si la vie du boss est 0, il est vaincu
            setBossDefeated(boss_colere);
        }
    }

    if (getBossDefeated(boss_colere) && !bossColereCleared) { // si le boss est vaincu et qu'il n'est pas nettoyé, on nettoie la map
        map.ClearBossNiveau3();
        bossColereCleared = true;
    }
}

//---------------------Pour debugger les dialogues-----------------------


void Game::loadDialoguesForMap(int mapIndex) {
    if (mapIndex != 6 && mapIndex != 4 && mapIndex != 2){ 
        if (!dialogue.loadFromJson("assets/dialogues/dialogues.json", mapIndex)) { // Chemin corrigé
            cerr << "Erreur lors du chargement des dialogues pour la map " << mapIndex <<endl;
        }
    }
}

//---------------------Switch Map-----------------------

void Game::switchMap() {
    if (mapIndex < static_cast<int>(maps.size()) - 1) { // si la map n'est pas la dernière, on change de map
        mapIndex++;
        loadDialoguesForMap(mapIndex); 
        gainlife(); // rajoute une vie si la map est la map 3, 5 ou 8
        mobPresent = false; // remet le mobPresent à false
    }
}

void Game::gainlife(){
    if (mapIndex==3 || mapIndex==5 || mapIndex==8){
        ply.increaseLife(); // rajoute une vie si la map est la map 3, 5 ou 8
    }
}

//---------------------Gestion des bosses-----------------------

// change la vie du boss
void Game::setLifeBoss(Boss& boss, int L) {
    boss.setLife(L);
}

// accesseur de la vie du boss
int Game::getLifeBoss(Boss& boss) const {
    return boss.getLife();
}

// change le statut du boss comme vaincu
void Game::setBossDefeated(Boss& boss) {
    boss.setDefeated(true);
}

// vérifie si le boss est vaincu
bool Game::getBossDefeated(const Boss& boss) const {
    return boss.isDefeated();
}


// vérifie si tous les dialogues ont été lus    
bool Game::areAllDialoguesRead() const {
    return (dialogue.getDialogueCount() == 0 && getBossDefeated(boss_final));
}

// vérifie si le jeu est terminé
void Game::isGameFinished(){
    if (areAllDialoguesRead()) {
        gameFinished = true;
    }
}

// accesseur de la variable gameFinished
bool Game::getGameFinished() const {
    return gameFinished;
}

// fin du jeu 
void Game::endGame(){
        guideExit = true;
}




//---------------------TEST DE REGRESSION-----------------------

void Game::testRegressionJeu() {
    cout << "=== Début des tests de régression du jeu ===" << endl;
    Game jeu;

    // Test initialisation
    cout << "Test initialisation : ";
    if (jeu.mapIndex == 0 && !jeu.ply.isDeadPlayer() && jeu.ply.getLives() > 0) {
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
    if (jeu.ply.getLives() > 0 && jeu.mapIndex == 0) {
        cout << "OK" << endl;
    } else {
        cout << "Erreur reset" << endl;
    }

    // Test perte de vie et mort
    cout << "Test perte de vie et mort : ";
    jeu.ply.setLives(1);
    jeu.looseLife();
    int vieply = jeu.ply.getLives();
    cout << "Vie du joueur : " << vieply << endl;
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
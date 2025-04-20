#include "Game.h"
#include <iostream>
#include <ctime>
using namespace std;

// ========================== Jeu en général ==========================

Game::Game() : dialogue() {
    reset();
    loadDialoguesForMap(mapIndex);
}

void Game::setQuit(bool p){
    quit = p;
}

bool Game::getQuit() const{
    return quit;
}

Map Game::getActive() const
{
    return maps[mapIndex];
}

Player& Game::getPly(){
    return ply;
}

void Game::resetVariables(){
    // jeu en général
    mapIndex = 0;
    temp = false;
    guideExit = false;
    //labyrinthe
    itemsCollected = 0;
    //colère
    bossColereCleared = false;
    //final
    final_phase = 1;
    nb_skull_final = 0;
    bossFinalCleared = false;
    
}

void Game::reset() {
    ply.reset();
    srand(time(NULL));
    resetVariables();

    maps.clear();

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

void Game::loadDialoguesForMap(int mapIndex) {
    if (!dialogue.loadFromJson("assets/dialogues/dialogues.json", mapIndex)) { // Chemin corrigé
        std::cerr << "Erreur lors du chargement des dialogues pour la map " << mapIndex << std::endl;
    }
}

bool Game::areAllDialoguesRead() const {
    return (dialogue.getDialogueCount() == 0 && getBossDefeated(boss_final));
}

void Game::isGameFinished(){
    if (areAllDialoguesRead()) {
        gameFinished = true;
    }
}

bool Game::getGameFinished() const {
    return gameFinished;
}

// ========================== Boss en général ==========================

void Game::setLifeBoss(Boss& boss, int L) {
    boss.setLife(L);
}
int Game::getLifeBoss(Boss& boss) const {
    return boss.getLife();
}
void Game::setBossDefeated(Boss& boss) {
    boss.setDefeated(true);
}

bool Game::getBossDefeated(const Boss& boss) const {
    return boss.isDefeated();
}

// ========================== Guide en général ==========================

void Game::guideToPlayer(){
    if (last_x_ply!=ply.getX() || last_y_ply!=ply.getY()){
        guide.setX(last_x_ply);
        guide.setY(last_y_ply);
        last_x_ply = ply.getX();
        last_y_ply = ply.getY();
    }
}

void Game::guideVillage(){
    if(!mobPresent){
        guide.setX(20);
        guide.setY(18);
        mobPresent = true;
    }
    
    guide.moveToPosition(maps[mapIndex], 14, 9);
    guide.moveToPosition(maps[mapIndex], 30, 7);

    if (guide.getX() == 30) {
        guideExit = true;
    }
}

bool Game::getGuideExit() const {
    return guideExit;
}

// ========================== Action automatique ==========================

void Game::playerLifeManagement() {
    if (ply.getLives() <= 0 && !ply.isDeadPlayer()) {
        ply.setIsDead(true);
        mapIndex = 10; 
        ply.teleportToOppositeDoor();
    }

    if (ply.isDeadPlayer() && ply.getLives() > 0) {

        mapIndex = 10;
        ply.reset();
        ply.setIsDead(false);
    }
}

void Game::levelManagement(time_t &start, time_t &current_time, Map& map){
    
    if (mapIndex < 8) {
        guideToPlayer();
    }
    if(getGameFinished()){
        endGame();
    }

    if (mapIndex == 2) {
        map.Level1(start);
    }
    else if (mapIndex == 4) {
        Level2(current_time, map);
            if (map.isOnObjet(ply.getX(), ply.getY())) {
            cout << "Objet récupéré !" << endl;
            map.setSpace(ply.getX(), ply.getY());
            itemsCollected++;
        }
    }
    else if (mapIndex == 6) {
        Level3(start);
    }
    else if (mapIndex == 8){
        guideVillage();
    }
    else if (mapIndex == 9) {
        final(start, current_time, map);
        isGameFinished();}
    
}

void Game::doorManagement(time_t &current_time, Map& map){
    if (map.isOnDoor(ply.getX(), ply.getY())) {
        ply.teleportToOppositeDoor();  // TP aux bonnes coordonnées
        switchMap();  // Change la carte
        start = current_time;
    }
}

void Game::damagePlayer(time_t &current_time, Map& map){
    if (map.isOnTrap(ply.getX(), ply.getY()) && (current_time - time_between_life_lose) > 1) {
        looseLife();
        time_between_life_lose = current_time;
    }
}

void Game::automaticActions()
{
    time_t current_time = time(NULL);
    Map& map = maps[mapIndex]; // map active
    if (temp == false) {
        start = current_time;
        temp = true;
    }

    levelManagement(start, current_time, map);
    playerLifeManagement();
    doorManagement(current_time, map);
    damagePlayer(current_time, map);
    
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

void Game::looseLife(){
    ply.decreaseLife();
}
void Game::switchMap() {
    if (mapIndex < static_cast<int>(maps.size()) - 1) {
        mapIndex++;
        loadDialoguesForMap(mapIndex);
        gainlife();
        mobPresent = false;
        cout << "mapIndex : " << mapIndex << endl;
    }
}
void Game::gainlife(){
    if (mapIndex==3 || mapIndex==5 || mapIndex==8){
        ply.increaseLife();
    }
}

// ========================== Gestion des monstres ==========================

bool Game::checkMonsterCollision(const Mob& monster, time_t current_time) {
    if (monster.getX() == ply.getX() && monster.getY() == ply.getY() && (current_time - time_between_life_lose) > 1) {
        cout << "Vous avez été touché par le boss !" << endl;
        looseLife();
        time_between_life_lose = current_time;
        return true;
    }
    return false;
}

// ========================== Gestion des levels ==========================

// ========================== Labyrihte ==========================
void Game::Level2(time_t current_time, Map& map) {
    if (!mobPresent) {
        knight = Mob(5,5);
        skeleton = Mob(10,15);
        monster = Mob(20, 5);
        mobPresent = true;
    }

    knight.moveAuto(map);
    skeleton.moveAuto(map);
    monster.moveAuto(map);
    
    bool estTouche = checkMonsterCollision(knight, current_time);
    estTouche = estTouche || checkMonsterCollision(skeleton, current_time);
    estTouche = estTouche || checkMonsterCollision(monster, current_time);

    if (estTouche && (current_time - time_between_life_lose) > 1) {
        cout << "Vous avez été touché par le boss !" << endl;
        looseLife();
        time_between_life_lose = current_time;
    }

    if (itemsCollected == 3) {
        map.setDoor(29, 9);
    }
}

// ========================== Boss Colere ==========================
void Game::Level3(time_t start) {

    if (!mobPresent) {
        setLifeBoss(boss_colere, 3); // init la vie du boss une seule fois
        mobPresent = true;
    }

    Map& activeMap = maps[mapIndex];

    if (!getBossDefeated(boss_colere)){
        activeMap.setTrapLvl3(start);
    }

    if (activeMap.isOnSkull(ply.getX(), ply.getY())) {
        cout << "dégats mis" << endl;
        activeMap.setSpace(ply.getX(), ply.getY());

        setLifeBoss(boss_colere, getLifeBoss(boss_colere) - 1);
        cout << "Dégat restant : " << getLifeBoss(boss_colere) << endl;

        if (getLifeBoss(boss_colere) <= 0) {
            cout << "YOU WIN" << endl;
            setBossDefeated(boss_colere);
        }
    }

    if (getBossDefeated(boss_colere) && !bossColereCleared) {
        cerr << "Nettoyage du boss niveau 3" << endl;
        activeMap.ClearBossNiveau3();
        bossColereCleared = true;
    }
}

// ========================== Niveau Final ==========================
void Game::final(time_t start, time_t current_time, Map& map){
    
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

    if (!getBossDefeated(boss_final)){
        map.finalboss_traps(start, final_phase);
        monsterFinal1.moveToPlayer(map, ply, monsterFinal2, monsterFinal3);
        monsterFinal2.moveToPlayer(map, ply, monsterFinal1, monsterFinal3);
        monsterFinal3.moveToPlayer(map, ply, monsterFinal1, monsterFinal2);

        bool estTouche = checkMonsterCollision(monsterFinal1, current_time);
        if (final_phase > 1) {
            estTouche = estTouche || checkMonsterCollision(monsterFinal2, current_time);
        }
        if (final_phase > 2) {
            estTouche = estTouche || checkMonsterCollision(monsterFinal3, current_time);
        }
    }
    
    if (map.isOnSkull(ply.getX(), ply.getY())) {
        map.setSpace(ply.getX(), ply.getY());
        nb_skull_final--;
        if (nb_skull_final == 0) {
            setLifeBoss(boss_final, getLifeBoss(boss_final) - 1);
            cout << "Dégat restant : " << getLifeBoss(boss_final) << endl;
            final_phase++;
            nb_skull_final = final_phase;
            final_phase_added = true;
        }
        if (getLifeBoss(boss_final) <= 0) {
            cout << "YOU WIN" << endl;
            setBossDefeated(boss_final);
        }
    }
    if (getBossDefeated(boss_final) && !bossFinalCleared) {
        cerr << "Nettoyage du boss final" << endl;
        map.ClearBossFinal();
        bossFinalCleared = true;
        loadDialoguesForMap(10);
    }
}


void Game::endGame(){
        guideExit = true;
}

// ========================== Test de régression ==========================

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
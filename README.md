# Vice

Le joueur incarne Leonardo, un personnage qui se réveille dans un monde ravagé par un virus mystérieux : Le Vice. Pour découvrir la vérité, il devra affronter différentes incarnations des 7 péchés capitaux, chacune proposant une épreuve unique inspirée de son vice.  
Le jeu mêle exploration, combat et résolution d’énigmes.

## Informations sur le projet

- **Nom du projet** : ViceGame
- **Participants** :
  - **LAANANI ILYAS** : p2308145  
  - **MEKKAOUI LEILA** : p2301688   
  - **STROOBANT ELIE** : p2306468  

---

## Fonctionnalités

- Déplacements (droite, gauche, haut, bas, dans plusieurs directions)
- Plusieurs monstres différents
- Plusieurs salles
- Plusieurs zones
- Barre de vie
- Animations
- Effets visuels
- Histoire

## Manuel d'utilisation de l'application

### Commandes

- **Déplacement** : `ZQSD`
- **Tutoriel sur menu** : `T`
- **Passer les dialogues** : `Entrée`
- **Quitter le jeu** : `X`
- ...

### Organisation des dossiers
- `src/` : Contient le code source du projet.
  - `src/core/` : Contient les fichiers sources du cœur du jeu.
  - `src/txt/` : Contient les fichiers spécifiques à la version console.
  - `src/sdl/` : Contient les fichiers spécifiques à la version graphique utilisant SDL.
- `bin/` : Contient les exécutables générés par le make.
- `obj/` : Contient les documents objets à compiler
- `doc/` : Contient la documentation générée par Doxygen.
- `assets/` : Contient les assets nécessaires au jeu.

### Compilation et exécution
1. **Générer les exécutables :**
   - Pour la version console : `make bin/txt`
   - Pour la version graphique : `make bin/sdl`
   - Pour les tests de régression : `make bin/test`

2. **Lancer le jeu :**
   - Version console : `make run-txt`
   - Version graphique : `make run-sdl`

3. **Lancer les tests de régression :**
   - `make run-test`

4. **Nettoyer le projet :**
   - Supprimer les fichiers temporaires et la documentation : `make clean`
   - Pour la version txt de Windows `make clean-win`

5. **Générer la documentation :**
   - `make docu`

---

## Utilisation et but de l'application

Le jeu **ViceGameLIFAPCD** est un projet éducatif visant à démontrer les concepts de programmation avancée. Il propose deux versions :
- Une version console pour une expérience textuelle.
- Une version graphique utilisant SDL pour une expérience visuelle.

### Fonctionnalités
- **Version console :**
  - Interface textuelle simple.
  - Support des interactions avec le clavier pour jouer.

- **Version graphique :**
  - Interface utilisateur avec des graphismes.
  - Support des interactions avec le clavier pour jouer (touche supplémentaire par rapport à la version console).

- **Tests de régression :**
  - Vérification des fonctionnalités du jeu.

---

## Prérequis

Pour compiler et exécuter le projet, assurez-vous d'avoir les bibliothèques et outils suivants installés :

1. **Outils de compilation :**
   - `g++` (compilateur C++).
   - `make` (outil de gestion de compilation).

2. **Bibliothèques pour la version graphique :**
   - `libsdl2-dev` : Bibliothèque SDL2.
   - `libsdl2-image-dev` : Gestion des images avec SDL2.
   - `libsdl2-ttf-dev` : Gestion des polices avec SDL2.
   - `libsdl2-mixer-dev` : Gestion du son avec SDL2.

3. **Bibliothèques pour le parsing JSON :**
   - `rapidjson` : Bibliothèque pour manipuler des fichiers JSON.

4. **Documentation :**
   - `doxygen` : Génération de documentation.
   - `graphviz` : Génération de graphes pour la documentation.

5. **Autres outils :**
   - `git` : Gestion de version (optionnel pour cloner le projet).

---

### Installation des dépendances sous Ubuntu

Pour installer les dépendances nécessaires, exécutez les commandes suivantes dans un terminal :
```bash
sudo apt update
sudo apt install g++ make libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev doxygen graphviz mesa-utils libgl1-mesa-dri
sudo apt-get install doxygen
```
### Installation des dépendances sous Windows pour txt

Pour installer les dépendances nécessaires, exécutez les commandes suivantes dans un terminal :
```bash
Set-ExecutionPolicy Bypass -Scope Process -Force
[System.Net.ServicePointManager]::SecurityProtocol = [System.Net.ServicePointManager]::SecurityProtocol -bor 3072
iex ((New-Object System.Net.WebClient).DownloadString('https://community.chocolatey.org/install.ps1'))
choco install make
choco install mingw -y
```

### Installation des dépendances sous Windows SDL

1. **Installer MSYS2** : https://www.msys2.org

2. **Dans la console, entrer les commandes suivantes :**
- `pacman -Syu` tant que la console a des mises à jours faire
   ```bash
   pacman -S mingw-w64-x86_64-toolchain
   pacman -S mingw-w64-x86_64-SDL2 \
             mingw-w64-x86_64-SDL2_image \
             mingw-w64-x86_64-SDL2_ttf \
             mingw-w64-x86_64-SDL2_mixer
   ```

3. **Ajouter le compilateur au PATH :**
   - Appuyer sur `Win + R`
   - Taper `sysdm.cpl`
   - Aller dans "Paramètres système avancés"
   - Cliquer sur "Variables d'environnement"
   - Cliquer sur "Path"
   - Cliquer sur "Nouveau"
   - Ajouter : `C:\msys64\mingw64\bin`




# ViceGameLIFAPCD
Notre jeu 

## Explication des formats
"Fichiers des données : format clair et approprié, bien spécifié dans la documentation"

## Manuel d'utilisation de l'application
### Organisation des dossiers
- `src/` : Contient le code source du projet.
- `src/core/` : Contient les fichiers sources du coeur du jeu.
- `src/txt/` : Contient les fichiers spécifiques à la version console.
- `src/sdl/` : Contient les fichiers spécifiques à la version graphique utilisant SDL.
- `bin/` : Contient les exécutables générés par le make.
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

5. **Générer la documentation :**
   - `make docu`

### Utilisation et but de l'application
Le jeu **ViceGameLIFAPCD** est un projet éducatif visant à démontrer les concepts de programmation avancée. Il propose deux versions :
- Une version console pour une expérience textuelle.
- Une version graphique utilisant SDL pour une expérience visuelle.

### Fonctionnalités
- **Version console :**
- Interface textuelle simple.
- Support des interactions avec le clavier pour jouer.

- **Version graphique :**
- Interface utilisateur avec des graphismes.
- Support des interactions avec le clavier pour jouer. (touche supplémentaire par rapport à la version console)

- **Tests de régression :**
- flm

### Prérequis
- on doit voir toutes les librairies installées ici
- La bibliothèque SDL2 pour la version graphique.
- L'outil `make` pour la gestion des commandes.

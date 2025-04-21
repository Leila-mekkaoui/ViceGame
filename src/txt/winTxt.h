#ifndef WINTXT_H
#define WINTXT_H

class WinTXT {
public:
    WinTXT(int width, int height); /** @brief Constructeur de WinTXT*/
    ~WinTXT() { if (window != nullptr) delete []window; } /** @brief Destructeur de WinTXT*/
    void clear(char c = ' '); /** @brief Efface la fenêtre*/
    void print(int x, int y, char c); /** @brief Affiche un caractère à la position (x, y)*/
    void print(int x, int y, char *c); /** @brief Affiche une chaîne de caractères à la position (x, y)*/
    void draw(int x = 0, int y = 0); /** @brief Dessine la fenêtre*/
    void pause(); /** @brief Met en pause la fenêtre*/
    char getCh(); /** @brief Obtient un caractère*/

private:
    int width, height; /** @brief Largeur et hauteur de la fenêtre*/
    char* window; /** @brief Fenêtre*/
};

void termClear();

#endif

#ifndef WINTXT_H
#define WINTXT_H
#include "src/core/Jeu.h"

class WinTXT {
public:
    WinTXT(int dx, int dy);
    void clear();
    void print(int x, int y, char c);
    void draw();
    char getCh();

private:
    int dimx, dimy;
    char* win;
};

#endif

#ifndef WINTXT_H
#define WINTXT_H

class WinTXT {
public:
    WinTXT(int dx, int dy);
    ~WinTXT() { if (win!=nullptr) delete []win; }
    void clear(char c = ' ');
    void print(int x, int y, char c);
    void print(int x, int y, char *c);
    void draw(int x = 0, int y = 0);
    void pause();
    char getCh();

private:
    int dimx, dimy;
    char* win;
};

void termClear();

#endif

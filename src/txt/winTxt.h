#ifndef WINTXT_H
#define WINTXT_H

class WinTXT {
public:
    WinTXT(int width, int height);
    ~WinTXT() { if (window != nullptr) delete []window; }
    void clear(char c = ' ');
    void print(int x, int y, char c);
    void print(int x, int y, char *c);
    void draw(int x = 0, int y = 0);
    void pause();
    char getCh();

private:
    int width, height;
    char* window;
};

void termClear();

#endif

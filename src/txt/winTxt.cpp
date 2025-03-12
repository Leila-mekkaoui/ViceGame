#include "winTxt.h"
#include <iostream>

WinTXT::WinTXT(int dx, int dy) : dimx(dx), dimy(dy) {
    win = new char[dimx * dimy];
}

void WinTXT::clear() {
    for (int i = 0; i < dimx * dimy; ++i) {
        win[i] = ' ';
    }
}

void WinTXT::print(int x, int y, char c) {
    if (x < 0 || y < 0 || x >= dimx || y >= dimy) return;
    win[y * dimx + x] = c;
}

void WinTXT::draw() {
    for (int y = 0; y < dimy; ++y) {
        for (int x = 0; x < dimx; ++x) {
            std::cout << win[y * dimx + x];
        }
        std::cout << std::endl;
    }
}

char WinTXT::getCh() {
    char c;
    std::cin >> c;
    return c;
}

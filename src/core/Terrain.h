#ifndef _TERRAIN_H
#define _TERRAIN_H

#include <vector>
#include <string>

class Terrain
{
private:
    std::vector<std::string> map;
    int width, height;

public:
    Terrain();

    char getXYasChar(int x, int y) const;
    int getDimX() const { return width; }
    int getDimY() const { return height; }

    void initMap();
};

#endif


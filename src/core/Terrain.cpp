#include "Terrain.h"

Terrain::Terrain()
{
    initMap();
}

void Terrain::initMap()
{
    // Exemple basique d'une map de jeu avec des espaces et des murs
    map = {
        "##########",
        "#        #",
        "#        #",
        "#        #",
        "#        #",
        "##########"
    };
    width = map[0].length();
    height = map.size();
}

char Terrain::getXYasChar(int x, int y) const
{
    if (x < 0 || y < 0 || x >= width || y >= height)
        return '#'; // Retourner un mur si les coordonnées sont hors limites
    return map[y][x];
}


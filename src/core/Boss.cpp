#include "Boss.h"
#include <stdlib.h>





Boss::Boss(){
    life = 0;
    maxLife = 0;
    defeated = false;
}


Boss::Boss(int L) : maxLife(L) {}



void Boss::setLife(int L)
{
    life = L;
}
int Boss::getLife() const
{
    return life;
}

int Boss::getMaxLife() const
{
    return maxLife;
}
bool Boss::isDefeated() const
{
    return defeated;
}
void Boss::setDefeated(bool d)
{
    defeated = d;
}   
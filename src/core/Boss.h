/**
@brief Module gérant un Boss
@file BossIA.h
@date 2025/04/02
*/

#ifndef _BOSS_H
#define _BOSS_H

#include "Map.h"
#include "Player.h"
#include <stdlib.h>

/**
@brief Un Boss
*/
class Boss
{

private:
    int life;
    int maxLife;
    bool defeated;

public:
    Boss();
    Boss(int L);
    void setLife(int L);
    int getLife() const;
    int getMaxLife() const;
    bool isDefeated() const;
    void setDefeated(bool d);
    void testRegressionBoss();

};

#endif

#ifndef PLAYER_H
#define PLAYER_H

class Player {
public:
    Player();
    void move(char direction);
    void render() const;

private:
    int x, y;
};

#endif



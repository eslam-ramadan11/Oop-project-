#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include "Board.h"

class Player {
private:
    std::string name;
    char symbol;
    int score;

public:
    Player(const std::string& name, char symbol);
    virtual ~Player();
    std::string getName() const;
    char getSymbol() const;
    int getScore() const;
    void addScore();
    virtual bool isComputer() const = 0;
    virtual int chooseMove(const Board& board, int clickedCell) const = 0;
};

#endif

#ifndef GAME_H
#define GAME_H

#include <string>
#include "Board.h"
#include "Player.h"

class Game {
private:
    Board board;
    Player* players[2];
    int turn;
    bool over;
    std::string status;

    void updateStatus();

public:
    Game();
    ~Game();
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    void newMatch(bool vsComputer);
    void newRound();
    bool play(int clickedCell);
    bool isComputerTurn() const;
    char getCell(int index) const;
    std::string getStatus() const;
    std::string getScoreText() const;
};

#endif

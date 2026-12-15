#ifndef HUMANPLAYER_H
#define HUMANPLAYER_H

#include "Player.h"

class HumanPlayer : public Player {
public:
    HumanPlayer(const std::string& name, char symbol);
    bool isComputer() const override;
    int chooseMove(const Board& board, int clickedCell) const override;
};

#endif

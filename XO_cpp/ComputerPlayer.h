#ifndef COMPUTERPLAYER_H
#define COMPUTERPLAYER_H

#include "Player.h"

class ComputerPlayer : public Player {
public:
    ComputerPlayer(const std::string& name, char symbol);
    bool isComputer() const override;
    int chooseMove(const Board& board, int clickedCell) const override;
};

#endif

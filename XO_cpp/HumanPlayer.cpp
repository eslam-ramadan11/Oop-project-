#include "HumanPlayer.h"

HumanPlayer::HumanPlayer(const std::string& name, char symbol)
    : Player(name, symbol) {
}

bool HumanPlayer::isComputer() const {
    return false;
}

int HumanPlayer::chooseMove(const Board&, int clickedCell) const {
    return clickedCell;
}

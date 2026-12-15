#include "ComputerPlayer.h"

ComputerPlayer::ComputerPlayer(const std::string& name, char symbol)
    : Player(name, symbol) {
}

bool ComputerPlayer::isComputer() const {
    return true;
}

int ComputerPlayer::chooseMove(const Board& board, int) const {
    char opponent = (getSymbol() == 'X') ? 'O' : 'X';

    int move = board.findWinningMove(getSymbol());
    if (move != -1) {
        return move;
    }

    move = board.findWinningMove(opponent);
    if (move != -1) {
        return move;
    }

    const int order[9] = {4, 0, 2, 6, 8, 1, 3, 5, 7};
    for (int i = 0; i < 9; i++) {
        if (board.isEmpty(order[i])) {
            return order[i];
        }
    }
    return -1;
}

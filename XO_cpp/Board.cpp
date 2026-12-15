#include "Board.h"

static const int LINES[8][3] = {
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
    {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
    {0, 4, 8}, {2, 4, 6}
};

Board::Board() {
    reset();
}

void Board::reset() {
    for (int i = 0; i < 9; i++) {
        cells[i] = ' ';
    }
}

bool Board::place(int index, char symbol) {
    if (index < 0 || index > 8 || !isEmpty(index)) {
        return false;
    }
    cells[index] = symbol;
    return true;
}

char Board::get(int index) const {
    return cells[index];
}

bool Board::isEmpty(int index) const {
    return cells[index] == ' ';
}

bool Board::isFull() const {
    for (int i = 0; i < 9; i++) {
        if (isEmpty(i)) {
            return false;
        }
    }
    return true;
}

bool Board::hasWon(char symbol) const {
    for (int i = 0; i < 8; i++) {
        if (cells[LINES[i][0]] == symbol &&
            cells[LINES[i][1]] == symbol &&
            cells[LINES[i][2]] == symbol) {
            return true;
        }
    }
    return false;
}

int Board::findWinningMove(char symbol) const {
    for (int i = 0; i < 9; i++) {
        if (isEmpty(i)) {
            Board copy = *this;
            copy.place(i, symbol);
            if (copy.hasWon(symbol)) {
                return i;
            }
        }
    }
    return -1;
}

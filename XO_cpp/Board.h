#ifndef BOARD_H
#define BOARD_H

class Board {
private:
    char cells[9];

public:
    Board();
    void reset();
    bool place(int index, char symbol);
    char get(int index) const;
    bool isEmpty(int index) const;
    bool isFull() const;
    bool hasWon(char symbol) const;
    int findWinningMove(char symbol) const;
};

#endif

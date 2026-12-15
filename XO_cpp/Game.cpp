#include "Game.h"
#include "HumanPlayer.h"
#include "ComputerPlayer.h"

Game::Game() : players{nullptr, nullptr}, turn(0), over(false) {
    newMatch(false);
}

Game::~Game() {
    delete players[0];
    delete players[1];
}

void Game::newMatch(bool vsComputer) {
    delete players[0];
    delete players[1];

    players[0] = new HumanPlayer("Player X", 'X');
    if (vsComputer) {
        players[1] = new ComputerPlayer("Computer", 'O');
    } else {
        players[1] = new HumanPlayer("Player O", 'O');
    }
    newRound();
}

void Game::newRound() {
    board.reset();
    turn = 0;
    over = false;
    updateStatus();
}

bool Game::play(int clickedCell) {
    if (over) {
        return false;
    }

    Player* current = players[turn];
    int move = current->chooseMove(board, clickedCell);
    if (!board.place(move, current->getSymbol())) {
        return false;
    }

    if (board.hasWon(current->getSymbol())) {
        current->addScore();
        over = true;
        status = current->getName() + " wins!";
    } else if (board.isFull()) {
        over = true;
        status = "Draw!";
    } else {
        turn = 1 - turn;
        updateStatus();
    }
    return true;
}

void Game::updateStatus() {
    status = "Turn: " + players[turn]->getName();
}

bool Game::isComputerTurn() const {
    return !over && players[turn]->isComputer();
}

char Game::getCell(int index) const {
    return board.get(index);
}

std::string Game::getStatus() const {
    return status;
}

std::string Game::getScoreText() const {
    return players[0]->getName() + ": " + std::to_string(players[0]->getScore()) +
           "    " +
           players[1]->getName() + ": " + std::to_string(players[1]->getScore());
}

#include "player.h"
#include <iostream>

HumanPlayer::HumanPlayer(bool isWhite) : Player(isWhite) {}

Move HumanPlayer::getMove(const Board& board) {
    int fromRow, fromCol, toRow, toCol;
    std::cout << "Enter your move (fromRow fromCol toRow toCol): ";
    std::cin >> fromRow >> fromCol >> toRow >> toCol;
    return Move(fromRow, fromCol, toRow, toCol);
}

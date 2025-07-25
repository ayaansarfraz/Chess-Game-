#include "textdisplay.h"
#include <iostream>

TextDisplay::TextDisplay() {
    display.resize(8, std::vector<char>(8, ' ')); // initialize with blanks
}

void TextDisplay::notify(const Board& board) {
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            const Piece* p = board.getPieceAt(row, col);
            if (p) {
                display[row][col] = p->getSymbol(); // use piece symbol
            } else {
                // Empty squares alternate between blank and underscore
                bool isDark = (row + col) % 2 != 0;
                display[row][col] = isDark ? '_' : ' ';
            }
        }
    }

    render(); //print out the board to screen everytime notify is called;

    if (board.isCheckmate(true)) {
        std::cout << "Checkmate! Black wins!" << std::endl;
    } else if (board.isCheckmate(false)) {
        std::cout << "Checkmate! White wins!" << std::endl;
    } else if (board.isInCheck(true)) {
        std::cout << "White is in check." << std::endl;
    } else if (board.isInCheck(false)) {
        std::cout << "Black is in check." << std::endl;
    } else if (board.isStalemate(true) || board.isStalemate(false)) {
        std::cout << "Stalemate!" << std::endl;
    }
}

void TextDisplay::render() const {
    for (int row = 7; row >= 0; --row) {
        std::cout << row + 1 << ' ';
        for (int col = 0; col < 8; ++col) {
            std::cout << display[row][col];
        }
        std::cout << '\n';
    }
    std::cout << "  abcdefgh\n";
}

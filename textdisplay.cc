#include "textdisplay.h"
#include "piece.h"

TextDisplay::TextDisplay() : board(nullptr) {}

void TextDisplay::setSource(Board* b) {
    board = b;
}

void TextDisplay::notify() {
    display();
}

void TextDisplay::display() const {
    if (!board) return;

    for (int row = 7; row >= 0; --row) {
        std::cout << row + 1 << " ";
        for (int col = 0; col < 8; ++col) {
            Piece* p = board->getPieceAt(row, col);
            if (p) {
                char c;
                switch (p->type()) {
                    case PieceType::Pawn:   c = 'P'; break;
                    case PieceType::Knight: c = 'N'; break;
                    case PieceType::Bishop: c = 'B'; break;
                    case PieceType::Rook:   c = 'R'; break;
                    case PieceType::Queen:  c = 'Q'; break;
                    case PieceType::King:   c = 'K'; break;
                    default: c = '?'; break;
                }
                if (!p->getIsWhite()) c = tolower(c);
                std::cout << c;
            } else {
                std::cout << ((row + col) % 2 == 0 ? ' ' : '_');
            }
        }
        std::cout << "\n" << std::endl;
    }

    std::cout << "  abcdefgh" << std::endl;
}

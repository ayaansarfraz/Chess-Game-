#include "rook.h"
#include "board.h"

Rook::Rook(bool isWhite) : Piece(isWhite) {}

char Rook::getSymbol() const {
    return isWhite ? 'R' : 'r';
}

bool Rook::canMove(const Board& board, int fromRow, int fromCol, 
                  int toRow, int toCol) const {
    if (!isValidPosition(toRow, toCol)) {
        return false;
    }
    
    return isHorizontalOrVerticalMove(fromRow, fromCol, toRow, toCol);
}

Piece* Rook::clone() const {
    return new Rook(isWhite);
}

bool Rook::isHorizontalOrVerticalMove(int fromRow, int fromCol, 
                                     int toRow, int toCol) const {
    return (fromRow == toRow && fromCol != toCol) ||  // Horizontal
           (fromCol == toCol && fromRow != toRow);    // Vertical
}

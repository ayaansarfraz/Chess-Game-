#include "bishop.h"
#include "board.h"
#include <cmath>

Bishop::Bishop(bool isWhite) : Piece(isWhite) {}

char Bishop::getSymbol() const {
    return isWhite ? 'B' : 'b';
}

bool Bishop::canMove(const Board& board, int fromRow, int fromCol, 
                    int toRow, int toCol) const {
    if (!isValidPosition(toRow, toCol)) {
        return false;
    }
    
    return isDiagonalMove(fromRow, fromCol, toRow, toCol);
}

Piece* Bishop::clone() const {
    return new Bishop(isWhite);
}

bool Bishop::isDiagonalMove(int fromRow, int fromCol, int toRow, int toCol) const {
    int rowDiff = std::abs(toRow - fromRow);
    int colDiff = std::abs(toCol - fromCol);
    return rowDiff == colDiff && rowDiff > 0;
}

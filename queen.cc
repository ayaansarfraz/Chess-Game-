#include "queen.h"
#include "board.h"
#include <cmath>

Queen::Queen(bool isWhite) : Piece(isWhite) {}

char Queen::getSymbol() const {
    return isWhite ? 'Q' : 'q';
}

bool Queen::canMove(const Board& board, int fromRow, int fromCol, 
                   int toRow, int toCol) const {
    // Check if destination is within board bounds
    if (!isValidPosition(toRow, toCol)) {
        return false;
    }
    
    // Queen can move horizontally, vertically, or diagonally
    if (!isHorizontalMove(fromRow, fromCol, toRow, toCol) &&
        !isVerticalMove(fromRow, fromCol, toRow, toCol) &&
        !isDiagonalMove(fromRow, fromCol, toRow, toCol)) {
        return false;
    }
    
    // Path must be clear (no pieces blocking)
    // This will be implemented once we have Board interface
    
    return true;
}

Piece* Queen::clone() const {
    return new Queen(isWhite);
}

bool Queen::isHorizontalMove(int fromRow, int fromCol, int toRow, int toCol) const {
    return fromRow == toRow && fromCol != toCol;
}

bool Queen::isVerticalMove(int fromRow, int fromCol, int toRow, int toCol) const {
    return fromCol == toCol && fromRow != toRow;
}

bool Queen::isDiagonalMove(int fromRow, int fromCol, int toRow, int toCol) const {
    int rowDiff = std::abs(toRow - fromRow);
    int colDiff = std::abs(toCol - fromCol);
    return rowDiff == colDiff && rowDiff > 0;
}

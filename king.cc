#include "king.h"
#include "board.h"
#include <cmath>

King::King(bool isWhite) : Piece(isWhite) {}

char King::getSymbol() const {
    return isWhite ? 'K' : 'k';
}

bool King::canMove(const Board& board, int fromRow, int fromCol, 
                  int toRow, int toCol) const {
    // Check if destination is within board bounds
    if (!isValidPosition(toRow, toCol)) {
        return false;
    }
    
    // Check if it's a one-square move
    if (!isOneSquareMove(fromRow, fromCol, toRow, toCol)) {
        return false;
    }
    
    // Check if destination square is empty or contains opponent's piece
    // (This will depend on Board implementation - assuming getPiece method)
    // For now, we'll assume the Board class handles this validation
    
    return true;
}

Piece* King::clone() const {
    return new King(isWhite);
}

bool King::isOneSquareMove(int fromRow, int fromCol, int toRow, int toCol) const {
    int rowDiff = std::abs(toRow - fromRow);
    int colDiff = std::abs(toCol - fromCol);
    
    // King can move one square in any direction (including diagonally)
    return (rowDiff <= 1 && colDiff <= 1) && (rowDiff + colDiff > 0);
}

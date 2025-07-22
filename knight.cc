#include "knight.h"
#include "board.h"
#include <cmath>

Knight::Knight(bool isWhite) : Piece(isWhite) {}

char Knight::getSymbol() const {
    return isWhite ? 'N' : 'n';
}

bool Knight::canMove(const Board& board, int fromRow, int fromCol, 
                    int toRow, int toCol) const {
    if (!isValidPosition(toRow, toCol)) {
        return false;
    }
    
    return isLMove(fromRow, fromCol, toRow, toCol);
}

Piece* Knight::clone() const {
    return new Knight(isWhite);
}

bool Knight::isLMove(int fromRow, int fromCol, int toRow, int toCol) const {
    int rowDiff = std::abs(toRow - fromRow);
    int colDiff = std::abs(toCol - fromCol);
    
    // L-shape: 2 squares in one direction, 1 square perpendicular
    return (rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2);
}

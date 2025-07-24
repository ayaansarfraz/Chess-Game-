#include "knight.h"
#include "board.h"
#include <cmath>

Knight::Knight(bool isWhite) : Piece(isWhite) {}

char Knight::getSymbol() const {
    return getIsWhite() ? 'N' : 'n';
}

bool Knight::canMove(const Board& board, int fromRow, int fromCol, 
                    int toRow, int toCol) const {
    if (!isValidPosition(toRow, toCol)) {
        return false;
    }
    
    if (!isLMove(fromRow, fromCol, toRow, toCol)) {
        return false;
    }
    
    // Knight jumps over pieces, so no path checking needed
    // Check destination square - can't capture own pieces
    Piece* destinationPiece = board.getPieceAt(toRow, toCol);
    if (destinationPiece && destinationPiece->getIsWhite() == getIsWhite()) {
        return false; // Can't capture own piece
    }
    
    return true;
}

Piece* Knight::clone() const {
    return new Knight(getIsWhite());
}

PieceType Knight::type() const {
    return PieceType::Knight;
}

bool Knight::isLMove(int fromRow, int fromCol, int toRow, int toCol) const {
    int rowDiff = std::abs(toRow - fromRow);
    int colDiff = std::abs(toCol - fromCol);
    
    // L-shape: 2 squares in one direction, 1 square perpendicular
    return (rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2);
}

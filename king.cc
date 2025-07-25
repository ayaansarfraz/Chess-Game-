#include "king.h"
#include "board.h"
#include <cmath>

King::King(bool isWhite) : Piece(isWhite) {}

char King::getSymbol() const {
    return getIsWhite() ? 'K' : 'k';
}

bool King::canMove(const Board& board, int fromRow, int fromCol, 
                  int toRow, int toCol) const {
    // Check if destination is within board bounds
    if (!isValidPosition(toRow, toCol)) {
        return false;
    }
    
    // Check if it's a castling move (king moves 2 squares horizontally)
    if (std::abs(toCol - fromCol) == 2 && fromRow == toRow) {
        // This is a potential castling move - allow it to pass to Board for full validation
        // Board will handle checking if king/rook have moved, path is clear, no check, etc.
        return true;
    }
    
    // Check if it's a one-square move
    if (!isOneSquareMove(fromRow, fromCol, toRow, toCol)) {
        return false;
    }
    
    // Check destination square - can't capture own pieces
    Piece* destinationPiece = board.getPieceAt(toRow, toCol);
    if (destinationPiece && destinationPiece->getIsWhite() == getIsWhite()) {
        return false; // Can't capture own piece
    }
    
    return true;
}

Piece* King::clone() const {
    return new King(getIsWhite());
}

PieceType King::type() const {
    return PieceType::King;
}

bool King::isOneSquareMove(int fromRow, int fromCol, int toRow, int toCol) const {
    int rowDiff = std::abs(toRow - fromRow);
    int colDiff = std::abs(toCol - fromCol);
    
    // King can move one square in any direction (including diagonally)
    return (rowDiff <= 1 && colDiff <= 1) && (rowDiff + colDiff > 0);
}

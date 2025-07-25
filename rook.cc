#include "rook.h"
#include "board.h"

Rook::Rook(bool isWhite) : Piece(isWhite) {}

char Rook::getSymbol() const {
    return getIsWhite() ? 'R' : 'r';
}

bool Rook::canMove(const Board& board, int fromRow, int fromCol, 
                  int toRow, int toCol) const {
    if (!isValidPosition(toRow, toCol)) {
        return false;
    }
    
    if (!isHorizontalOrVerticalMove(fromRow, fromCol, toRow, toCol)) {
        return false;
    }
    
    // Check if path is clear (no pieces blocking)
    if (!isPathClear(board, fromRow, fromCol, toRow, toCol)) {
        return false;
    }
    
    // Check destination square - can't capture own pieces
    Piece* destinationPiece = board.getPieceAt(toRow, toCol);
    if (destinationPiece && destinationPiece->getIsWhite() == getIsWhite()) {
        return false; // Can't capture own piece
    }
    
    return true;
}

Piece* Rook::clone() const {
    return new Rook(getIsWhite());
}

PieceType Rook::type() const {
    return PieceType::Rook;
}

bool Rook::isHorizontalOrVerticalMove(int fromRow, int fromCol, 
                                     int toRow, int toCol) const {
    return (fromRow == toRow && fromCol != toCol) ||  // Horizontal
           (fromCol == toCol && fromRow != toRow);    // Vertical
}

bool Rook::isPathClear(const Board& board, int fromRow, int fromCol, 
                      int toRow, int toCol) const {
    int rowStep = 0, colStep = 0;
    
    // Determine direction of movement  
    if (toRow != fromRow) {
        rowStep = (toRow > fromRow) ? 1 : -1;
    }
    if (toCol != fromCol) {
        colStep = (toCol > fromCol) ? 1 : -1;
    }
    
    // Check each square along the path (excluding destination)
    int currentRow = fromRow + rowStep;
    int currentCol = fromCol + colStep;
    
    while (currentRow != toRow || currentCol != toCol) {
        if (board.getPieceAt(currentRow, currentCol) != nullptr) {
            return false; // Path is blocked
        }
        currentRow += rowStep;
        currentCol += colStep;
    }
    
    return true; // Path is clear
}

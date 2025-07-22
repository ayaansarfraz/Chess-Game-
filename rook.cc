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
    
    if (!isHorizontalOrVerticalMove(fromRow, fromCol, toRow, toCol)) {
        return false;
    }
    
    // TODO: Check if path is clear (no pieces blocking)
    // if (!isPathClear(board, fromRow, fromCol, toRow, toCol)) {
    //     return false;
    // }
    
    // TODO: Check destination square - can't capture own pieces
    // Piece* destinationPiece = board.getPieceAt(toRow, toCol);
    // if (destinationPiece && destinationPiece->getIsWhite() == isWhite) {
    //     return false; // Can't capture own piece
    // }
    
    return true;
}

Piece* Rook::clone() const {
    return new Rook(isWhite);
}

bool Rook::isHorizontalOrVerticalMove(int fromRow, int fromCol, 
                                     int toRow, int toCol) const {
    return (fromRow == toRow && fromCol != toCol) ||  // Horizontal
           (fromCol == toCol && fromRow != toRow);    // Vertical
}

bool Rook::isPathClear(const Board& board, int fromRow, int fromCol, 
                      int toRow, int toCol) const {
    // TODO: Implement once Board::getPieceAt() is available
    // int rowStep = 0, colStep = 0;
    // 
    // // Determine direction of movement  
    // if (toRow != fromRow) {
    //     rowStep = (toRow > fromRow) ? 1 : -1;
    // }
    // if (toCol != fromCol) {
    //     colStep = (toCol > fromCol) ? 1 : -1;
    // }
    // 
    // // Check each square along the path (excluding destination)
    // int currentRow = fromRow + rowStep;
    // int currentCol = fromCol + colStep;
    // 
    // while (currentRow != toRow || currentCol != toCol) {
    //     if (board.getPieceAt(currentRow, currentCol) != nullptr) {
    //         return false; // Path is blocked
    //     }
    //     currentRow += rowStep;
    //     currentCol += colStep;
    // }
    
    return true; // Temporarily return true until Board interface is ready
}

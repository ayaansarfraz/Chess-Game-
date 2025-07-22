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
    
    if (!isDiagonalMove(fromRow, fromCol, toRow, toCol)) {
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

Piece* Bishop::clone() const {
    return new Bishop(isWhite);
}

bool Bishop::isDiagonalMove(int fromRow, int fromCol, int toRow, int toCol) const {
    int rowDiff = std::abs(toRow - fromRow);
    int colDiff = std::abs(toCol - fromCol);
    return rowDiff == colDiff && rowDiff > 0;
}

bool Bishop::isPathClear(const Board& board, int fromRow, int fromCol, 
                        int toRow, int toCol) const {
    // TODO: Implement once Board::getPieceAt() is available
    // int rowStep = (toRow > fromRow) ? 1 : -1;
    // int colStep = (toCol > fromCol) ? 1 : -1;
    // 
    // // Check each square along the diagonal path (excluding destination)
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

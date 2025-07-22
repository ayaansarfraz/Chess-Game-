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

bool Queen::isPathClear(const Board& board, int fromRow, int fromCol, 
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

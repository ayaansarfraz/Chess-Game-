#include "pawn.h"
#include "board.h"
#include <cmath>

Pawn::Pawn(bool isWhite) : Piece(isWhite) {}

char Pawn::getSymbol() const {
    return getIsWhite() ? 'P' : 'p';
}

bool Pawn::canMove(const Board& board, int fromRow, int fromCol, 
                  int toRow, int toCol) const {
    if (!isValidPosition(toRow, toCol)) {
        return false;
    }
    
    // Handle different types of pawn moves
    if (isForwardMove(fromRow, fromCol, toRow, toCol)) {
        // Forward moves: destination must be empty
        return board.getPieceAt(toRow, toCol) == nullptr;
    }
    
    if (isInitialTwoSquareMove(fromRow, fromCol, toRow, toCol)) {
        // Two-square move: both squares must be empty
        return board.getPieceAt(fromRow + getDirection(), toCol) == nullptr &&
               board.getPieceAt(toRow, toCol) == nullptr;
    }
    
    if (isDiagonalCapture(fromRow, fromCol, toRow, toCol)) {
        // Diagonal captures: destination must have enemy piece OR be en passant
        Piece* destinationPiece = board.getPieceAt(toRow, toCol);
        if (destinationPiece != nullptr && destinationPiece->getIsWhite() != getIsWhite()) {
            return true; // Normal diagonal capture
        }
        
        // Check for en passant capture
        return isEnPassantCapture(board, fromRow, fromCol, toRow, toCol);
    }
    
    return false; // Not a valid pawn move
}

Piece* Pawn::clone() const {
    return new Pawn(getIsWhite());
}

PieceType Pawn::type() const {
    return PieceType::Pawn;
}

bool Pawn::isForwardMove(int fromRow, int fromCol, int toRow, int toCol) const {
    return fromCol == toCol && toRow == fromRow + getDirection();
}

bool Pawn::isDiagonalCapture(int fromRow, int fromCol, int toRow, int toCol) const {
    return std::abs(toCol - fromCol) == 1 && toRow == fromRow + getDirection();
}

bool Pawn::isInitialTwoSquareMove(int fromRow, int fromCol, int toRow, int toCol) const {
    // White pawns start at row 1, black pawns at row 6
    int startingRow = getIsWhite() ? 1 : 6;
    return fromRow == startingRow && fromCol == toCol && 
           toRow == fromRow + 2 * getDirection();
}

int Pawn::getDirection() const {
    return getIsWhite() ? 1 : -1; // White moves up (+1), black moves down (-1)
}

bool Pawn::isEnPassantCapture(const Board& board, int fromRow, int fromCol, int toRow, int toCol) const {
    // En passant is only possible if:
    // 1. We're making a diagonal move to an empty square
    // 2. There's an enemy pawn adjacent to us horizontally
    // 3. That pawn just moved two squares (would need to check move history)
    
    // Check if destination square is empty (required for en passant)
    if (board.getPieceAt(toRow, toCol) != nullptr) {
        return false; // Not en passant if destination occupied
    }
    
    // Check if there's an enemy pawn in the square we're "capturing"
    int capturedPawnRow = fromRow; // Same row as our pawn
    int capturedPawnCol = toCol;   // Same column as destination
    
    Piece* adjacentPiece = board.getPieceAt(capturedPawnRow, capturedPawnCol);
    if (!adjacentPiece || 
        adjacentPiece->type() != PieceType::Pawn || 
        adjacentPiece->getIsWhite() == getIsWhite()) {
        return false; // No enemy pawn to capture
    }
    
    // Check if that pawn just moved two squares using Board's move history
    return board.wasLastMoveTwoSquarePawn(toCol);
}

bool Pawn::isAtPromotionRank(int row) const {
    // White pawns promote when reaching row 7 (top)
    // Black pawns promote when reaching row 0 (bottom)
    return (getIsWhite() && row == 7) || (!getIsWhite() && row == 0);
}

bool Pawn::canCaptureEnPassant(const Board& board, int fromRow, int fromCol, int toRow, int toCol) const {
    return isDiagonalCapture(fromRow, fromCol, toRow, toCol) && 
           isEnPassantCapture(board, fromRow, fromCol, toRow, toCol);
}

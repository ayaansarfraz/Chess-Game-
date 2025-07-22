#include "piece.h"

// Constructor
Piece::Piece(bool isWhite) : isWhite(isWhite) {}

// Getter for piece color
bool Piece::getIsWhite() const {
    return isWhite;
}

// Helper method to check if position is within 8x8 board
bool Piece::isValidPosition(int row, int col) {
    return row >= 0 && row < 8 && col >= 0 && col < 8;
}

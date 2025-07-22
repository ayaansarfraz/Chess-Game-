#include "pawn.h"
#include "board.h"
#include <cmath>

Pawn::Pawn(bool isWhite) : Piece(isWhite) {}

char Pawn::getSymbol() const {
    return isWhite ? 'P' : 'p';
}

bool Pawn::canMove(const Board& board, int fromRow, int fromCol, 
                  int toRow, int toCol) const {
    if (!isValidPosition(toRow, toCol)) {
        return false;
    }
    
    // Pawn can move forward one square, or two squares from starting position,
    // or capture diagonally
    return isForwardMove(fromRow, fromCol, toRow, toCol) ||
           isInitialTwoSquareMove(fromRow, fromCol, toRow, toCol) ||
           isDiagonalCapture(fromRow, fromCol, toRow, toCol);
}

Piece* Pawn::clone() const {
    return new Pawn(isWhite);
}

bool Pawn::isForwardMove(int fromRow, int fromCol, int toRow, int toCol) const {
    return fromCol == toCol && toRow == fromRow + getDirection();
}

bool Pawn::isDiagonalCapture(int fromRow, int fromCol, int toRow, int toCol) const {
    return std::abs(toCol - fromCol) == 1 && toRow == fromRow + getDirection();
}

bool Pawn::isInitialTwoSquareMove(int fromRow, int fromCol, int toRow, int toCol) const {
    // White pawns start at row 1, black pawns at row 6
    int startingRow = isWhite ? 1 : 6;
    return fromRow == startingRow && fromCol == toCol && 
           toRow == fromRow + 2 * getDirection();
}

int Pawn::getDirection() const {
    return isWhite ? 1 : -1; // White moves up (+1), black moves down (-1)
}

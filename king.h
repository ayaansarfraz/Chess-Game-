#ifndef KING_H
#define KING_H

#include "piece.h"

class King : public Piece {
public:
    explicit King(bool isWhite);
    
    char getSymbol() const override;
    bool canMove(const Board& board, int fromRow, int fromCol, 
                int toRow, int toCol) const override;
    Piece* clone() const override;
    PieceType type() const override;

private:
    // Helper method to check if move is exactly one square in any direction
    bool isOneSquareMove(int fromRow, int fromCol, int toRow, int toCol) const;
};

#endif

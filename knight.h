#ifndef KNIGHT_H
#define KNIGHT_H

#include "piece.h"

class Knight : public Piece {
public:
    explicit Knight(bool isWhite);
    
    char getSymbol() const override;
    bool canMove(const Board& board, int fromRow, int fromCol, 
                int toRow, int toCol) const override;
    Piece* clone() const override;
    PieceType type() const override;

private:
    bool isLMove(int fromRow, int fromCol, int toRow, int toCol) const;
};

#endif

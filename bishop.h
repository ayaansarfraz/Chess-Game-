#ifndef BISHOP_H
#define BISHOP_H

#include "piece.h"

class Bishop : public Piece {
public:
    explicit Bishop(bool isWhite);
    
    char getSymbol() const override;
    bool canMove(const Board& board, int fromRow, int fromCol, 
                int toRow, int toCol) const override;
    Piece* clone() const override;
    PieceType type() const override;

private:
    bool isDiagonalMove(int fromRow, int fromCol, int toRow, int toCol) const;
    
    // Helper method for path validation
    bool isPathClear(const Board& board, int fromRow, int fromCol, 
                    int toRow, int toCol) const;
};

#endif

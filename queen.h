#ifndef QUEEN_H
#define QUEEN_H

#include "piece.h"

class Queen : public Piece {
public:
    explicit Queen(bool isWhite);
    
    char getSymbol() const override;
    bool canMove(const Board& board, int fromRow, int fromCol, 
                int toRow, int toCol) const override;
    Piece* clone() const override;
    PieceType type() const override;

private:
    // Helper methods for different movement patterns
    bool isHorizontalMove(int fromRow, int fromCol, int toRow, int toCol) const;
    bool isVerticalMove(int fromRow, int fromCol, int toRow, int toCol) const;
    bool isDiagonalMove(int fromRow, int fromCol, int toRow, int toCol) const;
    
    // Helper method for path validation
    bool isPathClear(const Board& board, int fromRow, int fromCol, 
                    int toRow, int toCol) const;
};

#endif

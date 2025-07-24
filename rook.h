#ifndef ROOK_H
#define ROOK_H

#include "piece.h"

class Rook : public Piece {
public:
    explicit Rook(bool isWhite);
    
    char getSymbol() const override;
    bool canMove(const Board& board, int fromRow, int fromCol, 
                int toRow, int toCol) const override;
    Piece* clone() const override;
    PieceType type() const override;

private:
    bool isHorizontalOrVerticalMove(int fromRow, int fromCol, 
                                   int toRow, int toCol) const;
    
    // Helper method for path validation
    bool isPathClear(const Board& board, int fromRow, int fromCol, 
                    int toRow, int toCol) const;
};

#endif

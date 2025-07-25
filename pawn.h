#ifndef PAWN_H
#define PAWN_H

#include "piece.h"

class Pawn : public Piece {
public:
    explicit Pawn(bool isWhite);
    
    char getSymbol() const override;
    bool canMove(const Board& board, int fromRow, int fromCol, 
                int toRow, int toCol) const override;
    Piece* clone() const override;
    PieceType type() const override;

private:
    bool isForwardMove(int fromRow, int fromCol, int toRow, int toCol) const;
    bool isDiagonalCapture(int fromRow, int fromCol, int toRow, int toCol) const;
    bool isInitialTwoSquareMove(int fromRow, int fromCol, int toRow, int toCol) const;
    bool isEnPassantCapture(const Board& board, int fromRow, int fromCol, int toRow, int toCol) const;
    int getDirection() const; // +1 for white (moving up), -1 for black (moving down)
    
public:
    // Helper methods for Board to check pawn-specific conditions
    bool isAtPromotionRank(int row) const;
    bool canCaptureEnPassant(const Board& board, int fromRow, int fromCol, int toRow, int toCol) const;
};

#endif

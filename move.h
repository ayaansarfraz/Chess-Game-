#ifndef MOVE_H
#define MOVE_H

#include "piece.h"
#include <memory>



class Move {
public:
    int fromRow, fromCol;
    int toRow, toCol;
    bool isCastling = false;
    bool isPromotion = false;
    bool isEnPassant = false;
    PieceType promotionTo = PieceType::Queen;
    int enPassantCapturedRow = -1;
    int enPassantCapturedCol = -1;
    std::unique_ptr<Piece> captured = nullptr;
    std::unique_ptr<Piece> movedPiece = nullptr;

    Move(int fr, int fc, int tr, int tc)
        : fromRow(fr), fromCol(fc), toRow(tr), toCol(tc) {}
    Move(const Move& other);
    Move& operator=(const Move& other);
    Move(Move&&) noexcept = default;
    Move& operator=(Move&&) noexcept = default;
    ~Move() = default;
};

#endif



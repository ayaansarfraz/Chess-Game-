#include "move.h"

// Deep copy constructor
Move::Move(const Move& other)
    : fromRow(other.fromRow),
      fromCol(other.fromCol),
      toRow(other.toRow),
      toCol(other.toCol),
      isCastling(other.isCastling),
      isPromotion(other.isPromotion),
      isEnPassant(other.isEnPassant),
      promotionTo(other.promotionTo),
      enPassantCapturedRow(other.enPassantCapturedRow),
      enPassantCapturedCol(other.enPassantCapturedCol) {
    
    if (other.captured) {
        captured = std::unique_ptr<Piece>(other.captured->clone());
    }

    if (other.movedPiece) {
        movedPiece = std::unique_ptr<Piece>(other.movedPiece->clone());
    }
}

// Copy assignment operator using copy-and-swap idiom
Move& Move::operator=(const Move& other) {
    if (this == &other) return *this;

    fromRow = other.fromRow;
    fromCol = other.fromCol;
    toRow = other.toRow;
    toCol = other.toCol;
    isCastling = other.isCastling;
    isPromotion = other.isPromotion;
    isEnPassant = other.isEnPassant;
    promotionTo = other.promotionTo;
    enPassantCapturedRow = other.enPassantCapturedRow;
    enPassantCapturedCol = other.enPassantCapturedCol;

    captured = other.captured ? std::unique_ptr<Piece>(other.captured->clone()) : nullptr;
    movedPiece = other.movedPiece ? std::unique_ptr<Piece>(other.movedPiece->clone()) : nullptr;

    return *this;
}

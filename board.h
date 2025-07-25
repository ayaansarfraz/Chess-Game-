#ifndef BOARD_H
#define BOARD_H

#include <memory>
#include <vector>
#include "piece.h"
#include "move.h"
#include "observer.h"
#include "subject.h"
#include "move.h"

class Board : public Subject {
    mutable std::vector<std::vector<std::unique_ptr<Piece> > > grid;
    std::vector<Move> moveHistory;
    std::vector<Observer*> observers;

    // Castling move tracking - track if pieces have ever moved
    bool whiteKingMoved = false;
    bool blackKingMoved = false;
    bool whiteKingsideRookMoved = false;   // h1 rook
    bool whiteQueensideRookMoved = false;  // a1 rook
    bool blackKingsideRookMoved = false;   // h8 rook
    bool blackQueensideRookMoved = false;  // a8 rook

    // Helper methods for move validation
    std::unique_ptr<Piece> makeTemporaryMove(int fromRow, int fromCol, int toRow, int toCol) const;
    void undoTemporaryMove(int fromRow, int fromCol, int toRow, int toCol, std::unique_ptr<Piece> captured) const;
    std::unique_ptr<Piece> createPiece(PieceType type, bool isWhite);

public:
    Board();
    void reset();
    bool validPosition(int row, int col) const;
    bool isMoveLegal(const Move& move) const;
    bool makeMove(const Move& move, bool whiteTurn);
    bool undoMove();
    bool isInCheck(bool white) const;
    bool isCheckmate(bool white) const;
    bool isStalemate(bool white) const;

    
    Piece* getPieceAt(int row, int col) const;
    void setPieceAt(int row, int col, std::unique_ptr<Piece> piece);
    void removePieceAt(int row, int col);
    bool isAttacked(int row, int col, bool byWhite) const;
    
    // En passant support
    bool wasLastMoveTwoSquarePawn(int targetCol) const;

    // Castling support - check if pieces have moved
    bool hasKingMoved(bool isWhite) const;
    bool hasRookMoved(bool isWhite, bool kingside) const;

    void attach(Observer* obs) override;
    void detach(Observer* obs) override;
    void notifyObservers() override;
};

#endif

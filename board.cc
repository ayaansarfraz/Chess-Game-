#include "board.h"
#include "rook.h"
#include "knight.h"
#include "bishop.h"
#include "queen.h"
#include "king.h"
#include "pawn.h"
#include <algorithm>
#include <stdexcept>
#include <iostream>

// default ctor;
Board::Board() {
    grid.resize(8);
    for (int i = 0; i < 8; ++i) {
        grid[i].resize(8);
    }

    // reset(); 
}

// reset board to initial state, clear move history;
void Board::reset() {
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            grid[row][col] = nullptr;
        }
    }

    moveHistory.clear();

    // Reset castling move tracking flags
    whiteKingMoved = false;
    blackKingMoved = false;
    whiteKingsideRookMoved = false;
    whiteQueensideRookMoved = false;
    blackKingsideRookMoved = false;
    blackQueensideRookMoved = false;

    grid[0][0] = std::make_unique<Rook>(true);
    grid[0][1] = std::make_unique<Knight>(true);
    grid[0][2] = std::make_unique<Bishop>(true);
    grid[0][3] = std::make_unique<Queen>(true);
    grid[0][4] = std::make_unique<King>(true);
    grid[0][5] = std::make_unique<Bishop>(true);
    grid[0][6] = std::make_unique<Knight>(true);
    grid[0][7] = std::make_unique<Rook>(true);

    for (int col = 0; col < 8; ++col) {
        grid[1][col] = std::make_unique<Pawn>(true);
    }

    grid[7][0] = std::make_unique<Rook>(false);
    grid[7][1] = std::make_unique<Knight>(false);
    grid[7][2] = std::make_unique<Bishop>(false);
    grid[7][3] = std::make_unique<Queen>(false);
    grid[7][4] = std::make_unique<King>(false);
    grid[7][5] = std::make_unique<Bishop>(false);
    grid[7][6] = std::make_unique<Knight>(false);
    grid[7][7] = std::make_unique<Rook>(false);

    for (int col = 0; col < 8; ++col) {
        grid[6][col] = std::make_unique<Pawn>(false);
    }

    notifyObservers();
}

// return true is given position is in the board;
bool Board::validPosition(int row, int col) const {
    return row >= 0 && row < 8 && col >= 0 && col < 8;
}

//helper for isLegalMove
std::unique_ptr<Piece> Board::makeTemporaryMove(int fromRow, int fromCol, int toRow, int toCol) const {
    auto& src = grid[fromRow][fromCol];
    auto& dest = grid[toRow][toCol];

    std::unique_ptr<Piece> captured = std::move(dest);
    dest = std::move(src);

    return captured;
}

//helper for isLegalMove
void Board::undoTemporaryMove(int fromRow, int fromCol, int toRow, int toCol, std::unique_ptr<Piece> captured) const {
    auto& src = grid[fromRow][fromCol];
    auto& dest = grid[toRow][toCol];

    src = std::move(dest); 
    dest = std::move(captured);
}

// return true if move is allowed by movement rule,
// does not blocked by any pieces on the way,
// dest does not taken by a same color piece, and
// same color king is not under check after the move.
// return false ow.
bool Board::isMoveLegal(const Move& move) const {
    int fromRow = move.fromRow;
    int fromCol = move.fromCol;
    int toRow = move.toRow;
    int toCol = move.toCol;

    // check if from position and to opzition both on the board.
    if (!validPosition(fromRow, fromCol) || !validPosition(toRow, toCol)) return false;

    // get the moving piece, return false if there's no piece at
    // from position
    Piece* src = getPieceAt(fromRow, fromCol);
    if (!src) return false;

    bool isWhite = src->getIsWhite();

    // this if block is Castling
     if (src->type() == PieceType::King && abs(toCol - fromCol) == 2 && fromRow == toRow) {
        
        // Check if king has moved previously
        if (hasKingMoved(isWhite)) return false;
        
        // Check if target rook has moved previously
        bool isKingside = (toCol > fromCol);
        if (hasRookMoved(isWhite, isKingside)) return false;
        
        int rookCol = (toCol > fromCol) ? 7 : 0;
        Piece* rook = getPieceAt(fromRow, rookCol);
        if (!rook || rook->type() != PieceType::Rook || rook->getIsWhite() != isWhite) return false;

        int step = (toCol > fromCol) ? 1 : -1;
        for (int c = fromCol + step; c != rookCol; c += step) {
            if (getPieceAt(fromRow, c)) return false; // path blocked
        }

        // king is not under check and will not under check during the move
        for (int c = fromCol + step; c != toCol + step; c += step) {
            auto captured = makeTemporaryMove(fromRow, fromCol, fromRow, c);
            if (isInCheck(isWhite)) {
                undoTemporaryMove(fromRow, fromCol, fromRow, c, std::move(captured));
                return false;
            }
            undoTemporaryMove(fromRow, fromCol, fromRow, c, std::move(captured));
        }
        return true; // castling allowed
    }

    // determine if the move is a valid move
    if (!src->canMove(*this, fromRow, fromCol, toRow, toCol)) return false;

    auto captured = makeTemporaryMove(fromRow, fromCol, toRow, toCol);

    // determine if your king is in check after moving the a piece, if so
    // return false
    bool isStillSafe = !isInCheck(isWhite);

    undoTemporaryMove(fromRow, fromCol, toRow, toCol, std::move(captured));

    return isStillSafe;
}

// helper for makeMove, to achieve pawn promotion
std::unique_ptr<Piece> Board::createPiece(PieceType type, bool isWhite) {
    switch (type) {
        case PieceType::Queen: return std::make_unique<Queen>(isWhite);
        case PieceType::Rook: return std::make_unique<Rook>(isWhite);
        case PieceType::Bishop: return std::make_unique<Bishop>(isWhite);
        case PieceType::Knight: return std::make_unique<Knight>(isWhite);
        default: return std::make_unique<Queen>(isWhite);
    }
}


// implement the move if it's legal, add the move to history
bool Board::makeMove(const Move& move, bool whiteTurn) {
    int fromRow = move.fromRow, fromCol = move.fromCol;
    int toRow = move.toRow, toCol = move.toCol;

    if (!isMoveLegal(move)) return false;

    auto& src = grid[fromRow][fromCol];
    auto& dest = grid[toRow][toCol];

    // Track first moves for castling validation
    if (src->type() == PieceType::King) {
        if (src->getIsWhite()) {
            whiteKingMoved = true;
        } else {
            blackKingMoved = true;
        }
    } else if (src->type() == PieceType::Rook) {
        // Track rook moves from starting positions
        if (fromRow == 0 && fromCol == 0) {
            whiteQueensideRookMoved = true;  // a1 rook
        } else if (fromRow == 0 && fromCol == 7) {
            whiteKingsideRookMoved = true;   // h1 rook
        } else if (fromRow == 7 && fromCol == 0) {
            blackQueensideRookMoved = true;  // a8 rook
        } else if (fromRow == 7 && fromCol == 7) {
            blackKingsideRookMoved = true;   // h8 rook
        }
    }

    Move record = move;
    record.captured = std::move(dest);

    // castling
    if (src->type() == PieceType::King && abs(toCol - fromCol) == 2 && fromRow == toRow) {
        dest = std::move(src);
        int rookFromCol = (toCol > fromCol) ? 7 : 0;
        int rookToCol = (toCol > fromCol) ? toCol - 1 : toCol + 1;

        auto& rookSrc = grid[fromRow][rookFromCol];
        auto& rookDest = grid[fromRow][rookToCol];
        rookDest = std::move(rookSrc);

        
        record.isCastling = true;
    }
    
    // en passant capture
    else if (src->type() == PieceType::Pawn && 
        std::abs(toCol - fromCol) == 1 && 
        getPieceAt(toRow, toCol) == nullptr) {
        
        // Check if this is en passant (diagonal move to empty square with enemy pawn adjacent)
        int capturedRow = fromRow;
        int capturedCol = toCol;
        Piece* capturedPawn = getPieceAt(capturedRow, capturedCol);
        
        if (capturedPawn && 
            capturedPawn->type() == PieceType::Pawn && 
            capturedPawn->getIsWhite() != src->getIsWhite() &&
            wasLastMoveTwoSquarePawn(toCol)) {
            
            record.isEnPassant = true;
            record.enPassantCapturedRow = capturedRow;
            record.enPassantCapturedCol = capturedCol;
            record.captured = std::move(grid[capturedRow][capturedCol]);
        }
    }

    else if (src->type() == PieceType::Pawn &&
        ((src->getIsWhite() && toRow == 7) || (!src->getIsWhite() && toRow == 0))) {
        record.isPromotion = true;
        bool isWhite = src->getIsWhite(); 
        record.movedPiece = std::move(src);
        PieceType promoteTo = move.promotionTo;
        dest = createPiece(promoteTo, isWhite);
    } 
    
    else {
        dest = std::move(src);
    }



    moveHistory.push_back(std::move(record));

    notifyObservers();
    return true;
}

// move the piece from dest to src, put the
// captured piece back to dest(if there's any)
// remove the move from history;
bool Board::undoMove() {
    if (moveHistory.empty()) return false;

    Move last = std::move(moveHistory.back());
    moveHistory.pop_back();

    int fromRow = last.fromRow, fromCol = last.fromCol;
    int toRow = last.toRow, toCol = last.toCol;

    //if last move is pawn with promotion
    if (last.isPromotion) {
        grid[fromRow][fromCol] = std::move(last.movedPiece); 
        grid[toRow][toCol] = std::move(last.captured);     
    }

    // else if last move is en passant
    else if (last.isEnPassant) {
        grid[fromRow][fromCol] = std::move(grid[toRow][toCol]); // move pawn back
        grid[toRow][toCol] = nullptr;
        
        // restore captured pawn
        grid[last.enPassantCapturedRow][last.enPassantCapturedCol] = std::move(last.captured);
    }
    
    // else if last move is castling
    else if (last.isCastling) {
        grid[fromRow][fromCol] = std::move(grid[toRow][toCol]); // undo king
        grid[toRow][toCol] = nullptr;
        
        bool isWhite = grid[fromRow][fromCol] && grid[fromRow][fromCol]->getIsWhite();
        (isWhite) ? whiteKingMoved = false : blackKingMoved = false;

        int rookFromCol = (toCol > fromCol) ? 7 : 0; 
        int rookToCol = (toCol > fromCol) ? toCol - 1 : toCol + 1;
        grid[fromRow][rookFromCol] = std::move(grid[fromRow][rookToCol]);
        grid[fromRow][rookToCol] = nullptr; 
    }
    
    // regular move undo
    else {
        grid[fromRow][fromCol] = std::move(grid[toRow][toCol]);
        grid[toRow][toCol] = std::move(last.captured);
    }

    notifyObservers(); 
    return true;
}


// return true if given color king is under check,
// false ow;
bool Board::isInCheck(bool white) const {
    int kingRow = -1, kingCol = -1;
    //find your king
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            const auto& piece = grid[row][col];
            if (piece && piece->getIsWhite() == white && piece->type() == PieceType::King) {
                kingRow = row;
                kingCol = col;
                break;
            }
        }
    }

    if (kingRow == -1 || kingCol == -1) {
        throw std::runtime_error("King not found on the board.");
    }

    // see if any enemy's pieces can reach this position legally
    return isAttacked(kingRow, kingCol, !white);
}

// return true if given color king is under check
// and there's no possible move that can be taken
// by same color pieces that is legal(see islegalmove
// criteria from above).

bool Board::isCheckmate(bool white) const {
    if (!isInCheck(white)) return false;
    
    // check every your pieces and try every possible moves of it
    // if there's any move is legal(can move and make your king not in check)
    // then return false(not checkmate);
    for (int fromRow = 0; fromRow < 8; ++fromRow) {
        for (int fromCol = 0; fromCol < 8; ++fromCol) {
            const auto& piece = grid[fromRow][fromCol];
            if (piece && piece->getIsWhite() == white) {
                for (int toRow = 0; toRow < 8; ++toRow) {
                    for (int toCol = 0; toCol < 8; ++toCol) {
                        Move move{fromRow, fromCol, toRow, toCol};
                        if (isMoveLegal(move)) return false;
                    }
                }
            }
        }
    }

    // no move can run from check, return ture;
    return true;
}


// If given color pieces has no legal moves available, but its king not in check, 
// it is known as stalemate return true. Return false ow;
bool Board::isStalemate(bool white) const {
    // if incheck, not stalemate, return false;
    if (isInCheck(white))  return false;
    
    // if there's any legal move exist for currectly playing side,
    // not stalemate, return false;
    for (int fromRow = 0; fromRow < 8; ++fromRow) {
        for (int fromCol = 0; fromCol < 8; ++fromCol) {
            const auto& piece = grid[fromRow][fromCol];
            if (piece && piece->getIsWhite() == white) {
                for (int toRow = 0; toRow < 8; ++toRow) {
                    for (int toCol = 0; toCol < 8; ++toCol) {
                        Move move{fromRow, fromCol, toRow, toCol};
                        if (isMoveLegal(move)) return false;
                    }
                }
            }
        }
    }

    //return true otherwise;
    return true;
}



// return piece at given position;
Piece* Board::getPieceAt(int row, int col) const {
    return grid[row][col].get();  
}

// for setup mode
void Board::setPieceAt(int row, int col, std::unique_ptr<Piece> piece) {
    if (!validPosition(row, col)) return;
    grid[row][col] = std::move(piece);
    notifyObservers();
}

// for setup mode
void Board::removePieceAt(int row, int col) {
    if (!validPosition(row, col)) return;
    grid[row][col] = nullptr;
    notifyObservers();
}


// return true if piece(if have) at given position can be captured by
// any pieces of given color. return false ow;
bool Board::isAttacked(int row, int col, bool byWhite) const {
    for (int fromRow = 0; fromRow < 8; ++fromRow) {
        for (int fromCol = 0; fromCol < 8; ++fromCol) {
            const auto& piece = grid[fromRow][fromCol];
            if (piece && piece->getIsWhite() == byWhite) {
                if (piece->canMove(*this, fromRow, fromCol, row, col)) {
                    return true;
                }
            }
        }
    }
    return false;
}





void Board::attach(Observer* obs) {
    observers.emplace_back(obs);
}

void Board::detach(Observer* obs) {
    auto it = std::find(observers.begin(), observers.end(), obs);
    if (it != observers.end()) {
        observers.erase(it);
    }
}


void Board::notifyObservers() {
    for (auto* obs : observers) {
        obs->notify(*this);  
    }
}

// En passant support - check if last move was a two-square pawn move in target column
bool Board::wasLastMoveTwoSquarePawn(int targetCol) const {
    if (moveHistory.empty()) return false;
    
    const Move& lastMove = moveHistory.back();
    
    // Check if last move was a pawn moving two squares in the target column
    Piece* piece = getPieceAt(lastMove.toRow, lastMove.toCol);
    if (!piece || piece->type() != PieceType::Pawn) return false;
    
    return (lastMove.toCol == targetCol) && 
           (std::abs(lastMove.toRow - lastMove.fromRow) == 2);
}

// Castling support - check if king has moved
bool Board::hasKingMoved(bool isWhite) const {
    return isWhite ? whiteKingMoved : blackKingMoved;
}

// Castling support - check if rook has moved
bool Board::hasRookMoved(bool isWhite, bool kingside) const {
    if (isWhite) {
        return kingside ? whiteKingsideRookMoved : whiteQueensideRookMoved;
    } else {
        return kingside ? blackKingsideRookMoved : blackQueensideRookMoved;
    }
}


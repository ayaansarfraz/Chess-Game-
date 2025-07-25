#include "setupmode.h"
#include "piece.h"
#include "board.h"
#include "rook.h"
#include "knight.h"
#include "bishop.h"
#include "queen.h"
#include "king.h"
#include "pawn.h"
#include <stdexcept>
#include <cctype>

// Constructor: creates an empty board and defaults to white's turn
SetupMode::SetupMode()
    : board(std::make_unique<Board>()), turn("white") {}

// Resets the setup mode: clears board and resets turn to white
void SetupMode::reset() {
    // 创建一个空棋盘，不使用默认的初始化
    board = std::make_unique<Board>();
    
    // 清空棋盘，移除所有棋子
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            if (board->getPieceAt(row, col)) {
                board->removePieceAt(row, col);
            }
        }
    }
    
    turn = "white";
    
    // 发送通知更新显示
    board->notifyObservers();
}

// Add a piece by piece code and board position (e.g. 'k', "e1")
void SetupMode::addPiece(char pieceCode, const std::string& pos) {
    if (pos.length() != 2)
        throw std::invalid_argument("Position must be in format like 'e1'.");

    int col = pos[0] - 'a';
    int row = pos[1] - '1';

    if (!board->validPosition(row, col))
        throw std::invalid_argument("Position out of range.");

    bool isWhite = std::isupper(pieceCode);
    char code = std::toupper(pieceCode);

    std::unique_ptr<Piece> p;
    switch (code) {
        case 'K': p = std::make_unique<King>(isWhite); break;
        case 'Q': p = std::make_unique<Queen>(isWhite); break;
        case 'R': p = std::make_unique<Rook>(isWhite); break;
        case 'B': p = std::make_unique<Bishop>(isWhite); break;
        case 'N': p = std::make_unique<Knight>(isWhite); break;
        case 'P': p = std::make_unique<Pawn>(isWhite); break;
        default:
            throw std::invalid_argument("Invalid piece code.");
    }

    board->setPieceAt(row, col, std::move(p));
    board->notifyObservers();
}

// Remove the piece at the specified position
void SetupMode::removePiece(const std::string& pos) {
    if (pos.length() != 2)
        throw std::invalid_argument("Position must be in format like 'e1'.");

    int col = pos[0] - 'a';
    int row = pos[1] - '1'; // 将字符'1'到'8'转换为数字0到7

    if (!board->validPosition(row, col))
        throw std::invalid_argument("Position out of range.");

    board->removePieceAt(row, col);
    board->notifyObservers();
}

// Set the turn ("white" or "black")
void SetupMode::setTurn(const std::string& color) {
    if (color != "white" && color != "black")
        throw std::invalid_argument("Turn must be 'white' or 'black'.");
    turn = color;
}

// Check if the setup is valid (exactly one king per color, no pawns on first/last row, no king in check)
bool SetupMode::isValidBoard() const {
    int whiteKing = 0, blackKing = 0;
    // Check all board positions
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            Piece* p = board->getPieceAt(row, col);
            if (!p) continue;
            // Kings
            if (p->type() == PieceType::King)
                p->getIsWhite() ? ++whiteKing : ++blackKing;
            // Pawns on first/last row
            if (p->type() == PieceType::Pawn && (row == 0 || row == 7))
                return false;
        }
    }
    // Must have exactly one king of each color
    if (whiteKing != 1 || blackKing != 1)
        return false;
    // Neither king can be in check at the start
    if (board->isInCheck(true) || board->isInCheck(false))
        return false;
    return true;
}

// Return a pointer to the current board
Board* SetupMode::getBoard() const {
    return board.get();
}

// Return current turn ("white" or "black")
std::string SetupMode::getTurn() const {
    return turn;
}

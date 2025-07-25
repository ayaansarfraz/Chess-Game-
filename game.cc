#include "game.h"
#include <stdexcept>
#include "king.h"
#include "queen.h"
#include "rook.h"
#include "bishop.h"
#include "knight.h"
#include "pawn.h"

Game::Game()
    : board(std::make_unique<Board>()),
      whiteTurn(true),
      gameOngoing(false),
      whiteScore(0),
      blackScore(0),
      winner(nullptr)
{}

Game::~Game() {}

std::unique_ptr<Player> Game::createPlayer(const std::string& playerType, bool isWhite) {
    if (playerType == "human")        return std::make_unique<HumanPlayer>(isWhite);
    else if (playerType == "computer1") return std::make_unique<ComputerPlayerLv1>(isWhite);
    else if (playerType == "computer2") return std::make_unique<ComputerPlayerLv2>(isWhite);
    else if (playerType == "computer3") return std::make_unique<ComputerPlayerLv3>(isWhite);
    // computer4 not implemented yet
    throw std::invalid_argument("Invalid player type: " + playerType);
}

void Game::startGame(const std::string& whitePlayerType, const std::string& blackPlayerType, SetupMode* setup) {
    board = std::make_unique<Board>();
    
    // get an empty board
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            board->removePieceAt(row, col);
        }
    }
    
    if (setup) {
        // copy setup board to game board
        Board* setupBoard = setup->getBoard();
        for (int row = 0; row < 8; ++row) {
            for (int col = 0; col < 8; ++col) {
                Piece* p = setupBoard->getPieceAt(row, col);
                if (p) {
                    PieceType type = p->type();
                    bool isWhite = p->getIsWhite();
                    
                    std::unique_ptr<Piece> newPiece;
                    switch (type) {
                        case PieceType::King: newPiece = std::make_unique<King>(isWhite); break;
                        case PieceType::Queen: newPiece = std::make_unique<Queen>(isWhite); break;
                        case PieceType::Rook: newPiece = std::make_unique<Rook>(isWhite); break;
                        case PieceType::Bishop: newPiece = std::make_unique<Bishop>(isWhite); break;
                        case PieceType::Knight: newPiece = std::make_unique<Knight>(isWhite); break;
                        case PieceType::Pawn: newPiece = std::make_unique<Pawn>(isWhite); break;
                    }
                    
                    board->setPieceAt(row, col, std::move(newPiece));
                }
            }
        }
        
        whiteTurn = setup->getTurn() == "white";

    } else {
        board->reset();
        whiteTurn = true;
    }
    
    whitePlayer = createPlayer(whitePlayerType, true);
    blackPlayer = createPlayer(blackPlayerType, false);
    gameOngoing = true;
    winner = nullptr;
}

Move Game::getCurrentPlayerMove() {
    return getCurrentPlayer()->getMove(*board);
}

bool Game::makeMove(const Move& move) {
    if (!gameOngoing) return false;
    
    // see if it's the right player's turn
    Piece* piece = board->getPieceAt(move.fromRow, move.fromCol);
    if (!piece || piece->getIsWhite() != whiteTurn) return false;
    
    if (!board->isMoveLegal(move)) return false;
    board->makeMove(move, whiteTurn);

    // check if game ends
    bool oppIsWhite = !whiteTurn;
    if (board->isCheckmate(oppIsWhite)) {
        winner = getCurrentPlayer(); 
        if (whiteTurn) whiteScore += 1;
        else blackScore += 1;
        gameOngoing = false;
    } else if (board->isStalemate(oppIsWhite)) {
        winner = nullptr;
        whiteScore += 0.5;
        blackScore += 0.5;
        gameOngoing = false;
    }
    whiteTurn = !whiteTurn;
    return true;
}

bool Game::undoMove() {
    if (board->undoMove()) {
        whiteTurn = !whiteTurn;
        
        if (!gameOngoing) {
            gameOngoing = true;
            winner = nullptr;
        }
        return true;
    }
    return false;
}

void Game::resign() {
    if (!gameOngoing) return;
    winner = whiteTurn ? blackPlayer.get() : whitePlayer.get();
    if (winner == whitePlayer.get()) whiteScore += 1;
    else blackScore += 1;
    gameOngoing = false;
}

bool Game::isGameOver() const {
    return !gameOngoing;
}

bool Game::isWhiteTurn() const {
    return whiteTurn;
}

Player* Game::getCurrentPlayer() const {
    return whiteTurn ? whitePlayer.get() : blackPlayer.get();
}

bool Game::isCurrentPlayerComputer() const {
    Player* currentPlayer = getCurrentPlayer();
    return dynamic_cast<HumanPlayer*>(currentPlayer) == nullptr;
}

Player* Game::getWinner() const {
    return winner;
}

std::pair<double, double> Game::getScores() const {
    return {whiteScore, blackScore};
}

Board* Game::getBoard() const {
    return board.get();
}

void Game::resetBoard() {
    board = std::make_unique<Board>();
    whiteTurn = true;
    gameOngoing = false;
    winner = nullptr;
}

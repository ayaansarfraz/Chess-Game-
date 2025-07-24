#ifndef GAME_H
#define GAME_H

#include <memory>
#include <string>
#include <utility>
#include "board.h"
#include "player.h"
#include "move.h"
#include "setupmode.h"

class Game {
private:
    std::unique_ptr<Board> board;
    std::unique_ptr<Player> whitePlayer;
    std::unique_ptr<Player> blackPlayer;
    bool whiteTurn;
    bool gameOngoing;
    double whiteScore;
    double blackScore;
    Player* winner;

    std::unique_ptr<Player> createPlayer(const std::string& playerType, bool isWhite);

public:
    Game();
    ~Game();

    void startGame(const std::string& whitePlayerType, const std::string& blackPlayerType, SetupMode* setup = nullptr);

    
    Move getCurrentPlayerMove();

    // makeMove return true if a move is made successfully
    bool makeMove(const Move& move);

    // undo a move, return true if successful
    bool undoMove();

    // current player resign, score and game ongoing will change
    void resign();

    bool isGameOver() const;
    bool isWhiteTurn() const;
    Player* getCurrentPlayer() const;
    bool isCurrentPlayerComputer() const;

    Player* getWinner() const; 
    std::pair<double, double> getScores() const; 
    Board* getBoard() const;

    void resetBoard(); 

    const Player* getWhitePlayer() const { return whitePlayer.get(); }
    const Player* getBlackPlayer() const { return blackPlayer.get(); }
};

#endif 


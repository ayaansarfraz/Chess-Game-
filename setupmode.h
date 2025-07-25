#ifndef SETUPMODE_H
#define SETUPMODE_H

#include <string>
#include <memory>
#include "board.h"

// SetupMode manages custom board setup before the game starts.
class SetupMode {
private:
    std::unique_ptr<Board> board;  // Board under setup
    std::string turn;              // "white" or "black"

public:
    // Constructor: initializes an empty board and sets turn to white
    SetupMode();

    // Resets the setup board and turn to default values
    void reset();

    // Add a piece (by char code) to the specified position (e.g. 'K', "e1")
    void addPiece(char pieceCode, const std::string& pos);

    // Remove a piece from the specified position (e.g. "e1")
    void removePiece(const std::string& pos);

    // Set which color moves first ("white" or "black")
    void setTurn(const std::string& color);

    // Check if current board setup is valid for starting a game
    bool isValidBoard() const;

    // Get the current board (for copying into Game)
    Board* getBoard() const;

    // Get the current turn ("white" or "black")
    std::string getTurn() const;
};

#endif // SETUPMODE_H

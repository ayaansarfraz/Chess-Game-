// command_interpreter.cpp
// A lightweight text‑based command interpreter for the CS246 Chess project.
// --------------------------------------------------------------
// Responsibilities
//   * Read one line of input from std::cin
//   * Parse the command and its arguments
//   * Dispatch the request to the Game / Board / Player interfaces
//   * Provide informative error messages on malformed commands
//   * Manage “setup mode” state and its mini‑language (+, -, =, done)
//
// This file is **self‑contained**: it has no external dependencies beyond the
// standard library.  It delegates real chess logic to forward‑declared classes
// (Game, Board, Player) so it can compile early and let teammates implement
// the engine in parallel.
//
// Usage (main.cpp):
//   #include "command_interpreter.cpp"   // or build as separate TU
//   int main() {
//       CommandInterpreter ci;
//       ci.run();
//   }
// --------------------------------------------------------------

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>
#include <optional>
#include <functional>
#include <unordered_map>

// Forward declarations — real implementations live elsewhere
class Game;   // controls a single game instance
class Board;  // board representation & validation
class Player; // base for HumanPlayer / ComputerPlayer

//-----------------------------------------------------------------//
// Helper structs / enums
//-----------------------------------------------------------------//

struct Cell {
    int col = -1;   // 0..7  (a..h => 0..7)
    int row = -1;   // 0..7  (1..8 => 0..7)
    bool isValid() const { return col >= 0 && col < 8 && row >= 0 && row < 8; }
};

static std::optional<Square> parseSquare(const std::string &token) {
    if (token.size() != 2) return std::nullopt;
    char file = token[0];
    char rank = token[1];
    if (file < 'a' || file > 'h') return std::nullopt;
    if (rank < '1' || rank > '8') return std::nullopt;
    return Cell{file - 'a', rank - '1'};
}

//-----------------------------------------------------------------//
// CommandInterpreter class
//-----------------------------------------------------------------//
class CommandInterpreter {
  public:
    void run();

  private:
    enum class Mode { Normal, Setup } mode_ = Mode::Normal;

    // Active objects (created lazily when `game` command issued)
    std::unique_ptr<Game>  game_;

    // Utility
    static std::vector<std::string> tokenize(const std::string &line);

    // Handlers
    void handleNormal(const std::vector<std::string> &tok);
    void handleSetup(const std::vector<std::string> &tok);

    // Sub‑commands helpers
    void cmdGame(const std::vector<std::string> &tok);
    void cmdResign();
    void cmdMove(const std::vector<std::string> &tok);
    void cmdSetup();

    // Setup‑mode helpers
    void setupAddPiece(const std::string &piece, const Square &sq);
    void setupRemove(const Square &sq);
    void setupSetColour(const std::string &colour);
    void setupDone();

    // Error message helper
    static void syntaxError(const std::string &msg);
};

//-----------------------------------------------------------------//
// Public API
//-----------------------------------------------------------------//

void CommandInterpreter::run() {
    std::string line;
    while (std::cout << "> " && std::getline(std::cin, line)) {
        auto tok = tokenize(line);
        if (tok.empty()) continue;
        try {
            if (mode_ == Mode::Normal) handleNormal(tok);
            else                       handleSetup(tok);
        } catch (const std::exception &e) {
            std::cerr << "Error: " << e.what() << "\n";
        }
    }
    // EOF encountered (Ctrl‑D).  Final score printing delegated to Game.
    if (game_) {
        game_->printFinalScore();
    }
}

//-----------------------------------------------------------------//
// Tokenizer — splits by whitespace, preserves case.
//-----------------------------------------------------------------//

std::vector<std::string> CommandInterpreter::tokenize(const std::string &line) {
    std::istringstream iss(line);
    std::vector<std::string> out;
    std::string tok;
    while (iss >> tok) out.push_back(tok);
    return out;
}

//-----------------------------------------------------------------//
// Normal‑mode dispatcher
//-----------------------------------------------------------------//

void CommandInterpreter::handleNormal(const std::vector<std::string> &tok) {
    const std::string &cmd = tok[0];
    if      (cmd == "game")   cmdGame(tok);
    else if (cmd == "resign") cmdResign();
    else if (cmd == "move")   cmdMove(tok);
    else if (cmd == "setup")  cmdSetup();
    else                       syntaxError("unknown command");
}

//-----------------------------------------------------------------//
// Setup‑mode dispatcher
//-----------------------------------------------------------------//

void CommandInterpreter::handleSetup(const std::vector<std::string> &tok) {
    const std::string &cmd = tok[0];
    if (cmd == "+") {
        if (tok.size() != 3) return syntaxError("usage: + <piece> <square>");
        auto sq = parseSquare(tok[2]);
        if (!sq) return syntaxError("invalid square");
        setupAddPiece(tok[1], *sq);
    } else if (cmd == "-") {
        if (tok.size() != 2) return syntaxError("usage: - <square>");
        auto sq = parseSquare(tok[1]);
        if (!sq) return syntaxError("invalid square");
        setupRemove(*sq);
    } else if (cmd == "=") {
        if (tok.size() != 2) return syntaxError("usage: = <white|black>");
        setupSetColour(tok[1]);
    } else if (cmd == "done") {
        setupDone();
    } else {
        syntaxError("setup command unknown");
    }
}

//-----------------------------------------------------------------//
// Command implementations (stubs calling into Game)
//-----------------------------------------------------------------//

void CommandInterpreter::cmdGame(const std::vector<std::string> &tok) {
    if (tok.size() != 3) return syntaxError("usage: game <white-player> <black-player>");
    if (game_) {
        std::cout << "A game is already in progress. Finish it or resign first.\n";
        return;
    }
    // Factory creation of players delegated to Game.
    game_ = std::make_unique<Game>(tok[1], tok[2]);
    std::cout << "New game started. White to move.\n";
    game_->draw();
}

void CommandInterpreter::cmdResign() {
    if (!game_) { std::cout << "No active game to resign.\n"; return; }
    game_->resign();
    game_.reset();
}

void CommandInterpreter::cmdMove(const std::vector<std::string> &tok) {
    if (!game_) { std::cout << "No active game. Start with `game`.\n"; return; }
    if (tok.size() == 1) {
        // Computer move
        game_->computerMove();
    } else if (tok.size() == 3 || tok.size() == 4) {
        auto from = parseSquare(tok[1]);
        auto to   = parseSquare(tok[2]);
        if (!from || !to) return syntaxError("invalid square");
        char promo = 0;
        if (tok.size() == 4) promo = std::toupper(tok[3][0]);
        game_->humanMove(*from, *to, promo);
    } else {
        syntaxError("usage: move <from> <to> [promotion]");
    }
}

void CommandInterpreter::cmdSetup() {
    if (game_) { std::cout << "Cannot enter setup during a game.\n"; return; }
    mode_ = Mode::Setup;
    std::cout << "Entering setup mode. (+/-/=/<done>)\n";
    // Board reset delegated to Board singleton
    Board::instance().clear();
    Board::instance().draw();
}

//-----------------------------------------------------------------//
// Setup helpers (delegate to Board)
//-----------------------------------------------------------------//

void CommandInterpreter::setupAddPiece(const std::string &piece, const Square &sq) {
    Board::instance().placePiece(piece[0], sq.col, sq.row);
    Board::instance().draw();
}

void CommandInterpreter::setupRemove(const Square &sq) {
    Board::instance().removePiece(sq.col, sq.row);
    Board::instance().draw();
}

void CommandInterpreter::setupSetColour(const std::string &colour) {
    if (colour != "white" && colour != "black") return syntaxError("colour must be white or black");
    Board::instance().setSideToMove(colour == "white");
    Board::instance().draw();
}

void CommandInterpreter::setupDone() {
    if (!Board::instance().validateSetup()) {
        std::cout << "Setup invalid. Ensure exactly one white king, one black king, no pawns on first/last rank, and kings not in check.\n";
        return;
    }
    mode_ = Mode::Normal;
    std::cout << "Setup complete. Enter `game human human` or similar to start.\n";
}

//-----------------------------------------------------------------//
// Utility
//-----------------------------------------------------------------//

void CommandInterpreter::syntaxError(const std::string &msg) {
    std::cout << "Syntax error: " << msg << "\n";
}

//-----------------------------------------------------------------//
// Dummy stubs for Game / Board so this TU can compile standalone for now
//-----------------------------------------------------------------//
class Board {
  public:
    static Board &instance() { static Board b; return b; }
    void clear() {}
    void draw() const { /* CLI redraw stub */ }
    void placePiece(char /*piece*/, int /*c*/, int /*r*/) {}
    void removePiece(int /*c*/, int /*r*/) {}
    void setSideToMove(bool /*white*/) {}
    bool validateSetup() const { return true; }
};

class Game {
  public:
    Game(const std::string &/*w*/, const std::string &/*b*/) {}
    void draw() const {}
    void resign() const { std::cout << "Player resigned. (stub)\n"; }
    void computerMove() const { std::cout << "Computer moves. (stub)\n"; }
    void humanMove(Square, Square, char) const { std::cout << "Human move executed. (stub)\n"; }
    void printFinalScore() const { std::cout << "Final Score:\nWhite: 0\nBlack: 0\n"; }
};

//-----------------------------------------------------------------//
// End of file

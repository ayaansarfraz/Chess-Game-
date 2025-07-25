#include "commandinterpreter.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include "game.h"
#include "move.h"
#include "setupmode.h"

CommandInterpreter::CommandInterpreter()
    : gameStarted(false), inSetupMode(false),
      game(nullptr), setupMode(std::make_unique<SetupMode>()), textdisplay() {}

void CommandInterpreter::run() {
    std::string input;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, input)) {
            if (game) {
                std::cout << "Final Score:\n";
                auto score = game->getScores();
                std::cout << "White: " << score.first << std::endl;
                std::cout << "Black: " << score.second << std::endl;
            }
            break;
        }
        processCommand(input);
    }
}

void CommandInterpreter::processCommand(const std::string &input) {
    try {
        if (inSetupMode) {
            processSetupCommand(input);
        } else {
            processGameCommand(input);
        }
    } catch (const std::exception &e) {
        std::cout << "Error: " << e.what() << std::endl;
    }
}

// ----------- Setup Mode ------------
void CommandInterpreter::processSetupCommand(const std::string &input) {
    std::istringstream iss(input);
    std::string command;
    iss >> command;
    if (command == "done") {
        if (setupMode->isValidBoard()) {
            inSetupMode = false;
            std::cout << "Setup finished." << std::endl;
        } else {
            std::cout << "Invalid setup: must have exactly one white king, one black king, no pawns on first/last row, and no king in check." << std::endl;
        }
    } else if (command == "+") {
        char piece;
        std::string pos;
        iss >> piece >> pos;
        if (!iss || pos.size() != 2) {
            std::cout << "Error: usage + <piece><pos>, e.g., + K e1" << std::endl;
            return;
        }
        setupMode->addPiece(piece, pos);
    } else if (command == "-") {
        std::string pos;
        iss >> pos;
        if (!iss || pos.size() != 2) {
            std::cout << "Error: usage - <pos>, e.g., - e1" << std::endl;
            return;
        }
        setupMode->removePiece(pos);
    } else if (command == "=") {
        std::string color;
        iss >> color;
        if (color != "white" && color != "black") {
            std::cout << "Error: usage = white|black" << std::endl;
            return;
        }
        setupMode->setTurn(color);
    } else {
        std::cout << "Invalid setup command: " << command << std::endl;
    }
}

// ----------- Game Mode --------------
void CommandInterpreter::processGameCommand(const std::string &input) {
    std::istringstream iss(input);
    std::string command;
    iss >> command;

    // Setup must take place before game start
    if (command == "setup" && !gameStarted) {
        inSetupMode = true;
        setupMode->reset();
        std::cout << "Entered setup mode." << std::endl;
        return;
    }

    
    if (command == "game" && !gameStarted && !inSetupMode) {
        std::string white, black;
        iss >> white >> black;
        if (white.empty() || black.empty()) {
            std::cerr << "Error: Both player types required for game command." << std::endl;
            return;
        }
        game = std::make_unique<Game>();
        game->startGame(white, black, setupMode.get());
        
        game->getBoard()->attach(&textdisplay); // attach textdisplay;

        gameStarted = true;
        std::cout << "Game started." << std::endl;
        
        // 
        while (game->isCurrentPlayerComputer() && !game->isGameOver()) {
            Move autoMove = game->getCurrentPlayer()->getMove(*game->getBoard());
            game->makeMove(autoMove);
        }
        return;
    }

    if (!gameStarted) {
        std::cerr << "Error: Start a game first using 'game' command." << std::endl;
        return;
    }

    if (command == "move") {
        bool isComputer = game->isCurrentPlayerComputer();
        std::string from, to, promo;
        iss >> from >> to >> promo;
        if (isComputer) {
            if (!from.empty()) {
                std::cout << "Error: Computer move does not take arguments." << std::endl;
                return;
            }
            Move autoMove = game->getCurrentPlayer()->getMove(*game->getBoard());
            if (!game->makeMove(autoMove)) {
                std::cout << "Error: Computer made an illegal move." << std::endl;
            }
        } else {
            if (from.empty() || to.empty()) {
                std::cout << "Error: usage move <from> <to> [Q|R|B|N]" << std::endl;
                return;
            }
            try {
                Move m = parseMoveString(from, to, promo);
                if (!game->makeMove(m)) {
                    std::cout << "Error: Illegal move." << std::endl;
                }
            } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << std::endl;
            }
        }
    }

    else if (command == "undo") {
        if (!game->undoMove()) {
            std::cout << "Error: Nothing to undo." << std::endl;
        }
    }
    else if (command == "resign") {
        game->resign();
        gameStarted = false;
        std::cout << "Game resigned." << std::endl;
    }
    else if (command == "help") {
        std::cout << "Commands:\n"
            << "setup                # enter setup mode\n"
            << "game [w] [b]         # start a new game, players are human/computer1-4\n"
            << "move <from> <to> [Q] # move, pawn promote optional\n"
            << "undo                 # undo move\n"
            << "resign               # resign\n"
            << "quit                 # quit and print final score\n";
    }
    else {
        std::cout << "Invalid command: " << command << std::endl;
    }
}

Move CommandInterpreter::parseMoveString(const std::string &from, const std::string &to, const std::string &promo) {
    if (from.length() != 2 || to.length() != 2)
        throw std::invalid_argument("Invalid move coordinates");
    int fromCol = from[0] - 'a';
    int fromRow = '8' - from[1];
    int toCol = to[0] - 'a';
    int toRow = '8' - to[1];
    if (fromCol < 0 || fromCol > 7 || fromRow < 0 || fromRow > 7 ||
        toCol < 0 || toCol > 7 || toRow < 0 || toRow > 7) {
        throw std::invalid_argument("Move out of range");
    }
    Move m(fromRow, fromCol, toRow, toCol);
    if (!promo.empty()) {
        m.isPromotion = true;
        char pc = std::tolower(promo[0]);
        if (pc == 'q') m.promotionTo = PieceType::Queen;
        else if (pc == 'r') m.promotionTo = PieceType::Rook;
        else if (pc == 'n') m.promotionTo = PieceType::Knight;
        else if (pc == 'b') m.promotionTo = PieceType::Bishop;
        else throw std::invalid_argument("Invalid promotion piece");
    }
    return m;
}


#include "commandinterpreter.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include "game.h"
#include "move.h"
#include "setupmode.h"

CommandInterpreter::CommandInterpreter()
    : gameStarted(false), inSetupMode(false),
      game(nullptr), setupMode(std::make_unique<SetupMode>()), textdisplay(),
      totalWhiteScore(0), totalBlackScore(0), 
      usedSetupMode(false) {}

void CommandInterpreter::run() {
    std::string input;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, input)) {
            displayFinalScore();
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
            // 标记已使用setup模式
            usedSetupMode = true;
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
        // 在setup模式下也将textdisplay附加到board上，使每次棋子变更都能显示
        setupMode->getBoard()->attach(&textdisplay);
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
        
        // 仅当用户完成了setup并且没有被重置时，才使用setup模式
        if (usedSetupMode) {
            game->startGame(white, black, setupMode.get());
        } else {
            game->startGame(white, black, nullptr);
        }
        
        game->getBoard()->attach(&textdisplay); // attach textdisplay;

        gameStarted = true;
        std::cout << "Game started." << std::endl;
        game->getBoard()->notifyObservers();
        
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
            // 电脑玩家走子：忽略任何参数
            if (!from.empty()) {
                std::cout << "Warning: Computer move does not need arguments, ignoring them." << std::endl;
            }
            Move autoMove = game->getCurrentPlayerMove();
            if (!game->makeMove(autoMove)) {
                std::cout << "Error: Computer made an illegal move." << std::endl;
            }
        } else {
            // 人类玩家走子：需要提供坐标
            if (from.empty() || to.empty()) {
                std::cout << "Error: usage move <from> <to> [Q|R|B|N]" << std::endl;
                return;
            }
            try {
                Move m = parseMoveString(from, to, promo);
                if (!game->makeMove(m)) {
                    std::cout << "Error: Illegal move." << std::endl;
                    return;
                }
            } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << std::endl;
                return;
            }
        }
        
        // 检查游戏是否结束，如果结束则更新总分
        if (game->isGameOver()) {
            updateScores();
            gameStarted = false;
            // 游戏结束时重置setup模式标记
            usedSetupMode = false;
        }
    }

    else if (command == "undo") {
        if (!game->undoMove()) {
            std::cout << "Error: Nothing to undo." << std::endl;
        }
    }
    else if (command == "resign") {
        game->resign();
        updateScores();
        gameStarted = false;
        // 在游戏认输后重置setup模式标记
        usedSetupMode = false;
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
    int fromCol = from[0] - 'a'; // a-h 对应 0-7
    int fromRow = from[1] - '1'; // 1-8 对应 0-7
    int toCol = to[0] - 'a';
    int toRow = to[1] - '1';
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

void CommandInterpreter::updateScores() {
    if (game) {
        auto scores = game->getScores();
        totalWhiteScore += scores.first;
        totalBlackScore += scores.second;
    }
}

void CommandInterpreter::displayFinalScore() {
    std::cout << "Final Score:\n";
    std::cout << "White: " << totalWhiteScore << std::endl;
    std::cout << "Black: " << totalBlackScore << std::endl;
}


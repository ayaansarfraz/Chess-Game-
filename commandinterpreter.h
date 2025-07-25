#ifndef COMMAND_INTERPRETER_H
#define COMMAND_INTERPRETER_H

#include <memory>
#include <string>
#include "textdisplay.h"
#include "graphicsdisplay.h"
#include "game.h"
#include "move.h"
#include "setupmode.h"

class CommandInterpreter {
    std::unique_ptr<Game> game;
    std::unique_ptr<SetupMode> setupMode;
    bool gameStarted;
    bool inSetupMode;
    TextDisplay textdisplay;
    GraphicsDisplay graphicalDisplay;
    
    double totalWhiteScore;
    double totalBlackScore;
    
    bool usedSetupMode;

public:
    CommandInterpreter();
    void run();

private:
    void processCommand(const std::string &input);
    void processSetupCommand(const std::string &input);
    void processGameCommand(const std::string &input);
    Move parseMoveString(const std::string &from, const std::string &to, const std::string &promo);
    void updateScores(); 
    void displayFinalScore(); 
};

#endif


#ifndef COMMAND_INTERPRETER_H
#define COMMAND_INTERPRETER_H

#include <memory>
#include <string>
#include "textdisplay.h"
#include "game.h"
#include "move.h"
#include "setupmode.h"

class CommandInterpreter {
    std::unique_ptr<Game> game;
    std::unique_ptr<SetupMode> setupMode;
    bool gameStarted;
    bool inSetupMode;
    TextDisplay textdisplay;
    
    // 添加累积分数变量
    double totalWhiteScore;
    double totalBlackScore;
    
    // 添加标记是否使用了setup模式的变量
    bool usedSetupMode;

public:
    CommandInterpreter();
    void run();

private:
    void processCommand(const std::string &input);
    void processSetupCommand(const std::string &input);
    void processGameCommand(const std::string &input);
    Move parseMoveString(const std::string &from, const std::string &to, const std::string &promo);
    void updateScores(); // 从当前游戏更新总分
    void displayFinalScore(); // 显示最终总分
};

#endif


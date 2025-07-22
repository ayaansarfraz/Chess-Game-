#ifndef PLAYER_H
#define PLAYER_H

#include <memory>
#include "board.h"
#include "move.h"

class Player {
protected:
    bool isWhite;

public:
    Player(bool isWhite);
    virtual ~Player() = default;
    virtual Move getMove(const Board& board) = 0;
    bool getIsWhite() const;
};

class HumanPlayer : public Player {
public:
    HumanPlayer(bool isWhite);
    Move getMove(const Board& board) override;
};

class ComputerPlayerLv1 : public Player {
public:
    ComputerPlayerLv1(bool isWhite);
    Move getMove(const Board& board) override;
};

class ComputerPlayerLv2 : public Player {
public:
    ComputerPlayerLv2(bool isWhite);
    Move getMove(const Board& board) override;
};

class ComputerPlayerLv3 : public Player {
public:
    ComputerPlayerLv3(bool isWhite);
    Move getMove(const Board& board) override;
};

class ComputerPlayerLv4 : public Player {
public:
    ComputerPlayerLv4(bool isWhite);
    Move getMove(const Board& board) override;
};

#endif
#ifndef TEXTDISPLAY_H
#define TEXTDISPLAY_H

#include "observer.h"
#include "board.h"
#include <vector>
#include <string>

class TextDisplay : public Observer {
    std::vector<std::vector<char>> display;  

public:
    TextDisplay();
    void notify(const Board& board) override; // updated notify
    void render() const;                      // output to std::cout
};

#endif


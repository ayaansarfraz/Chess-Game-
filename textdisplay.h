#ifndef TEXTDISPLAY_H
#define TEXTDISPLAY_H

#include "observer.h"
#include "board.h"
#include <iostream>
#include <vector>
#include <string>

class TextDisplay : public Observer {
    Board* board;
public:
    TextDisplay();
    void notify() override;
    void setSource(Board* board) override;
    void display() const;
};

#endif

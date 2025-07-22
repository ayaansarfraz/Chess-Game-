#ifndef TEXTDISPLAY_H
#define TEXTDISPLAY_H

#include "observer.h"
#include <vector>
#include <string>

class TextDisplay : public Observer {
    Board* source;
public:
    TextDisplay();
    void notify() override;
    void setSource(Board* board) override;
    void draw() const;
};

#endif

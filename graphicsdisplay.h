#ifndef GRAPHICSDISPLAY_H
#define GRAPHICSDISPLAY_H

#include "observer.h"

class GraphicsDisplay : public Observer {
    Board* source;
public:
    GraphicsDisplay();
    void notify(const Board& board) override;
    void setSource(Board* board);
    void render(); 
};

#endif

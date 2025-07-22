#ifndef GRAPHICSDISPLAY_H
#define GRAPHICSDISPLAY_H

#include "observer.h"

class GraphicsDisplay : public Observer {
    Board* source;
public:
    GraphicsDisplay();
    void notify() override;
    void setSource(Board* board) override;
    void render(); 
};

#endif

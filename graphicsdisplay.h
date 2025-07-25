#ifndef GRAPHICSDISPLAY_H
#define GRAPHICSDISPLAY_H

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <vector>
#include <string>
#include "observer.h"

class Board;

class GraphicsDisplay: public Observer {
    Display *d;
    Window w;
    GC gc;
    int s;
    const int gridSize;
    const int cellSize;
    int width, height;
    unsigned long colours[5];
    
    
    std::vector<std::vector<char>> displayState;
    std::string statusMsg;
    
    enum {White=0, Black, Red, Green, Blue};
    
    void fillRectangle(int x, int y, int width, int height, int colour);
    void drawString(int x, int y, std::string msg);
    
public:
    GraphicsDisplay(int gridSize = 8, int cellSize = 50);
    ~GraphicsDisplay();
    
    void notify(const Board& board) override;
    void render() const; 
};

#endif

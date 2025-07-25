#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include "graphicsdisplay.h"
#include "board.h"
#include <string>
#include <cstdlib>
#include <unistd.h>
#include <iostream>


GraphicsDisplay::GraphicsDisplay(int gridSize, int cellSize) : 
    gridSize{gridSize}, cellSize{cellSize}, statusMsg{""} {
    
    width = gridSize * cellSize + 100;
    height = gridSize * cellSize + 100;
    
    
    displayState.resize(gridSize, std::vector<char>(gridSize, ' '));
    
    
    d = XOpenDisplay(NULL);
    if (d == NULL) {
        std::cerr << "Cannot open display" << std::endl;
        exit(1);
    }
    
    s = DefaultScreen(d);
    w = XCreateSimpleWindow(d, RootWindow(d, s), 10, 10, width, height, 1,
                          BlackPixel(d, s), WhitePixel(d, s));
    XSelectInput(d, w, ExposureMask | KeyPressMask);
    XMapRaised(d, w);

    Pixmap pix = XCreatePixmap(d, w, width, height, DefaultDepth(d, DefaultScreen(d)));
    gc = XCreateGC(d, pix, 0, (XGCValues *)0);

    XFlush(d);
    XFlush(d);

    
    XColor xcolour;
    Colormap cmap;
    char color_vals[5][10]={"white", "black", "red", "green", "blue"};

    cmap = DefaultColormap(d, DefaultScreen(d));
    for (int i = 0; i < 5; ++i) {
        XParseColor(d, cmap, color_vals[i], &xcolour);
        XAllocColor(d, cmap, &xcolour);
        colours[i] = xcolour.pixel;
    }

    XSetForeground(d, gc, colours[Black]);

    
    XSizeHints hints;
    hints.flags = (USPosition | PSize);
    hints.height = hints.base_height = height;
    hints.width = hints.base_width = width;

    XSetNormalHints(d, w, &hints);

    XSynchronize(d, True);

    usleep(1000);
    
    
    render();
    
   
    int titleX = gridSize * cellSize / 2 - 50;
    int titleY = gridSize * cellSize + 50;
    drawString(titleX, titleY, "ChessGame");
}

GraphicsDisplay::~GraphicsDisplay() {
    XFreeGC(d, gc);
    XCloseDisplay(d);
}

void GraphicsDisplay::fillRectangle(int x, int y, int width, int height, int colour) {
    XSetForeground(d, gc, colours[colour]);
    XFillRectangle(d, w, gc, x, y, width, height);
    XSetForeground(d, gc, colours[Black]);
}

void GraphicsDisplay::drawString(int x, int y, std::string msg) {
    XDrawString(d, w, DefaultGC(d, s), x, y, msg.c_str(), msg.length());
}

void GraphicsDisplay::notify(const Board& board) {
    
    for (int row = 0; row < gridSize; ++row) {
        for (int col = 0; col < gridSize; ++col) {
            const Piece* p = board.getPieceAt(row, col);
            if (p) {
                displayState[row][col] = p->getSymbol();
            } else {
                
                displayState[row][col] = ' ';
            }
        }
    }
    
    
    statusMsg = "";
    if (board.isCheckmate(true)) {
        statusMsg = "Checkmate! Black wins!";
    } else if (board.isCheckmate(false)) {
        statusMsg = "Checkmate! White wins!";
    } else if (board.isInCheck(true)) {
        statusMsg = "White is in check.";
    } else if (board.isInCheck(false)) {
        statusMsg = "Black is in check.";
    } 
    
    
    render();
}

void GraphicsDisplay::render() const {
    
    for (int row = 0; row < gridSize; ++row) {
        for (int col = 0; col < gridSize; ++col) {
            
            int colour = ((row + col) % 2 == 0) ? White : Black;
            
            
            const_cast<GraphicsDisplay*>(this)->fillRectangle(
                col * cellSize, 
                (gridSize - 1 - row) * cellSize, 
                cellSize, 
                cellSize, 
                colour
            );
            
            
            if (row == 0) {
                
                char colLabel = 'a' + col;
                std::string label(1, colLabel);
                const_cast<GraphicsDisplay*>(this)->drawString(
                    col * cellSize + cellSize - 10, 
                    gridSize * cellSize + 15, 
                    label
                );
            }
            
            if (col == 0) {
                
                std::string label = std::to_string(row + 1);
                const_cast<GraphicsDisplay*>(this)->drawString(
                    gridSize * cellSize + 10, 
                    (gridSize - row) * cellSize - 15, 
                    label
                );
            }
            
            
            char symbol = displayState[row][col];
            if (symbol != ' ') {
                std::string pieceSymbol(1, symbol);
                
                
                int textX = col * cellSize + cellSize/2 - 5;
                int textY = (gridSize - row) * cellSize - cellSize/2 + 5;
                
                
                bool isWhitePiece = (symbol >= 'A' && symbol <= 'Z');
                XSetForeground(const_cast<GraphicsDisplay*>(this)->d, 
                             const_cast<GraphicsDisplay*>(this)->gc, 
                             colours[isWhitePiece ? Blue : Red]);
                
                XDrawString(const_cast<GraphicsDisplay*>(this)->d, 
                          const_cast<GraphicsDisplay*>(this)->w, 
                          const_cast<GraphicsDisplay*>(this)->gc, 
                          textX, textY, 
                          pieceSymbol.c_str(), 
                          pieceSymbol.length());
                          
                XSetForeground(const_cast<GraphicsDisplay*>(this)->d, 
                             const_cast<GraphicsDisplay*>(this)->gc, 
                             colours[Black]);
            }
        }
    }
    
    
    const_cast<GraphicsDisplay*>(this)->fillRectangle(0, gridSize * cellSize + 20, gridSize * cellSize, 30, White);
    const_cast<GraphicsDisplay*>(this)->drawString(10, gridSize * cellSize + 40, statusMsg);
    
    
    XFlush(const_cast<GraphicsDisplay*>(this)->d);
}

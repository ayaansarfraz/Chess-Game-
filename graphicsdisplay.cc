#include "graphicsdisplay.h"
#include "board.h"

GraphicsDisplay::GraphicsDisplay() : source{nullptr} {}

void GraphicsDisplay::setSource(Board* board) {
    source = board;
}

void GraphicsDisplay::notify() {
    render();
}

void GraphicsDisplay::render() {
    // Placeholder for graphical rendering logic
}

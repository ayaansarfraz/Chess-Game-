#include "textdisplay.h"
#include "board.h"

#include <iostream>

TextDisplay::TextDisplay() : source{nullptr} {}

void TextDisplay::setSource(Board* board) {
    source = board;
}

void TextDisplay::notify() {
    draw();
}

void TextDisplay::draw() const {
    if (!source) return;

    // You will implement logic here to print the board using source->getPieceAt(row, col) or similar
}

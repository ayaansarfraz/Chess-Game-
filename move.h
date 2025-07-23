#ifndef MOVE_H
#define MOVE_H

#include <memory>
#include "piece.h"

struct Move {
    int fromRow;
    int fromCol;
    int toRow;
    int toCol;

    std::unique_ptr<Piece> captured;

    Move(int fr, int fc, int tr, int tc)
        : fromRow(fr), fromCol(fc), toRow(tr), toCol(tc), captured(nullptr) {}
};

#endif

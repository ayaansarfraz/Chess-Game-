// computerplayerlv3.cc
#include "player.h"
#include <vector>
#include <limits>

ComputerPlayerLv3::ComputerPlayerLv3(bool isWhite) : Player(isWhite) {}

int pieceValue(PieceType t) {
    switch (t) {
        case PieceType::Pawn: return 1;
        case PieceType::Knight:
        case PieceType::Bishop: return 3;
        case PieceType::Rook: return 5;
        case PieceType::Queen: return 9;
        default: return 0;
    }
}

Move ComputerPlayerLv3::getMove(const Board& board) {
    Move bestMove(0, 0, 0, 0);
    int bestScore = std::numeric_limits<int>::min();

    for (int r1 = 0; r1 < 8; ++r1) {
        for (int c1 = 0; c1 < 8; ++c1) {
            const auto* p = board.getPieceAt(r1, c1);
            if (p && p->getIsWhite() == isWhite) {
                for (int r2 = 0; r2 < 8; ++r2) {
                    for (int c2 = 0; c2 < 8; ++c2) {
                        Move move(r1, c1, r2, c2);
                        if (board.isMoveLegal(move)) {
                            const auto* target = board.getPieceAt(r2, c2);
                            int gain = target ? pieceValue(target->type()) : 0;
                            if (gain > bestScore) {
                                bestScore = gain;
                                bestMove = move;
                            }
                        }
                    }
                }
            }
        }
    }

    return bestMove;
}

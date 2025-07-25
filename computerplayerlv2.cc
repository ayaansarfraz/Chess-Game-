// computerplayerlv2.cc
#include "player.h"
#include <vector>

ComputerPlayerLv2::ComputerPlayerLv2(bool isWhite) : Player(isWhite) {}

Move ComputerPlayerLv2::getMove(const Board& board) {
    std::vector<Move> captures;
    std::vector<Move> allMoves;

    for (int r1 = 0; r1 < 8; ++r1) {
        for (int c1 = 0; c1 < 8; ++c1) {
            const auto* p = board.getPieceAt(r1, c1);
            if (p && p->getIsWhite() == isWhite) {
                for (int r2 = 0; r2 < 8; ++r2) {
                    for (int c2 = 0; c2 < 8; ++c2) {
                        Move move(r1, c1, r2, c2);
                        if (board.isMoveLegal(move)) {
                            allMoves.push_back(move);
                            if (board.getPieceAt(r2, c2)) {
                                captures.push_back(move);
                            }
                        }
                    }
                }
            }
        }
    }

    if (!captures.empty()) return captures[0];
    if (!allMoves.empty()) return allMoves[0];

    return Move(0, 0, 0, 0);
}

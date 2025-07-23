// computerplayerlv1.cc
#include "player.h"
#include <vector>
#include <cstdlib>
#include <ctime>

ComputerPlayerLv1::ComputerPlayerLv1(bool isWhite) : Player(isWhite) {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

Move ComputerPlayerLv1::getMove(const Board& board) {
    std::vector<Move> legalMoves;

    for (int r1 = 0; r1 < 8; ++r1) {
        for (int c1 = 0; c1 < 8; ++c1) {
            const auto* p = board.getPieceAt(r1, c1);
            if (p && p->getIsWhite() == isWhite) {
                for (int r2 = 0; r2 < 8; ++r2) {
                    for (int c2 = 0; c2 < 8; ++c2) {
                        Move move(r1, c1, r2, c2);
                        if (board.isMoveLegal(move)) {
                            legalMoves.emplace_back(move);
                        }
                    }
                }
            }
        }
    }

    if (!legalMoves.empty()) {
        int idx = std::rand() % legalMoves.size();
        return legalMoves[idx];
    }

    return Move(0, 0, 0, 0); // fallback
}

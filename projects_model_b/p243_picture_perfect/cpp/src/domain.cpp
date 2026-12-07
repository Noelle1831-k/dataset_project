#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

i64 Piece::edgeOn(int side) const {
    const int index = ((side - static_cast<int>(rot)) % 4 + 4) % 4;
    return edges[index];
}

string Piece::state() const {
    return placed ? "placed" : "idle";
}

Piece buildPiece(i64 id, i64 row, i64 col, const Piece &edges) {
    Piece piece;
    piece.id = id;
    piece.row = row;
    piece.col = col;
    piece.rot = 0;
    piece.placed = false;
    piece.fit = 0;
    for (int side = 0; side < 4; side += 1) {
        piece.edges[side] = edges.edges[side];
    }
    return piece;
}

bool neighbourSlot(i64 row, i64 col, int side, i64 &nextRow, i64 &nextCol) {
    nextRow = row;
    nextCol = col;
    if (side == 0) {
        nextRow -= 1;
    } else if (side == 1) {
        nextCol += 1;
    } else if (side == 2) {
        nextRow += 1;
    } else {
        nextCol -= 1;
    }
    return nextRow >= 0 && nextCol >= 0 && nextRow <= 49 && nextCol <= 49;
}

int oppositeSide(int side) {
    return (side + 2) % 4;
}

i64 evaluateFit(const Piece &piece, const Registry &repo) {
    i64 total = 0;
    for (int side = 0; side < 4; side += 1) {
        i64 nextRow = 0;
        i64 nextCol = 0;
        if (!neighbourSlot(piece.row, piece.col, side, nextRow, nextCol)) {
            continue;
        }
        const Piece *other = repo.at(nextRow, nextCol);
        if (other == nullptr || !other->placed) {
            continue;
        }
        if (piece.edgeOn(side) == other->edgeOn(oppositeSide(side))) {
            total += 25;
        } else {
            total -= 15;
        }
    }
    if (total < 0) {
        return 0;
    }
    if (total > 100) {
        return 100;
    }
    return total;
}

i64 gradeOf(i64 fit) {
    i64 band = 0;
    const i64 cuts[3] = {25, 50, 75};
    for (i64 cut : cuts) {
        if (fit >= cut) {
            band += 1;
        }
    }
    return band;
}

JournalEntry snapshotOf(const Piece &piece) {
    JournalEntry before;
    before.id = piece.id;
    before.rot = piece.rot;
    before.placed = piece.placed;
    before.fit = piece.fit;
    return before;
}

void restorePiece(Piece &piece, const JournalEntry &before) {
    piece.rot = before.rot;
    piece.placed = before.placed;
    piece.fit = before.fit;
}

} // namespace engine

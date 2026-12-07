#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
constexpr int SLOT_FIT = 120;
constexpr int ROT_FIT = 80;
constexpr int HINT_COST = 10;
}

Piece engine::makePiece(const string &id, const string &cat, int targetSlot, int targetRot) {
    Piece piece;
    piece.id = id;
    piece.cat = cat;
    piece.targetSlot = targetSlot;
    piece.targetRot = targetRot;
    piece.slot = 0;
    piece.rot = 0;
    return piece;
}

int engine::pieceFit(const Piece &piece) {
    int slotPart = piece.slot == piece.targetSlot ? SLOT_FIT : 0;
    int rotPart = piece.rot == piece.targetRot ? ROT_FIT : 0;
    return slotPart + rotPart;
}

int engine::pieceScore(const Piece &piece) {
    return max(0, pieceFit(piece) - HINT_COST * piece.hints);
}

string engine::pieceState(const Piece &piece) {
    if (piece.slot == 0) return "pending";
    if (piece.slot == piece.targetSlot && piece.rot == piece.targetRot) return "solved";
    if (piece.slot == piece.targetSlot) return "aligned";
    if (piece.rot == piece.targetRot) return "twisted";
    return "misplaced";
}

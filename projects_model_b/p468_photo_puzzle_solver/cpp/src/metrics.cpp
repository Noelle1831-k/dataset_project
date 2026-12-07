#include "common.hpp"
using namespace std;
using namespace engine;

string engine::pieceLine(const Piece &piece) {
    return "PIECE id=" + piece.id + " cat=" + piece.cat + " target_slot=" + to_string(piece.targetSlot) +
           " target_rot=" + to_string(piece.targetRot) + " slot=" + to_string(piece.slot) +
           " rot=" + to_string(piece.rot) + " state=" + pieceState(piece) + " fit=" +
           to_string(pieceFit(piece)) + " hints=" + to_string(piece.hints) + " moves=" +
           to_string(piece.moves) + " turns=" + to_string(piece.turns) + " score=" + to_string(pieceScore(piece));
}

string engine::rankLine(int index, const Row &row) {
    int completion = (row.solved * 10000) / row.pieces;
    return "RANK pos=" + to_string(index) + " cat=" + row.cat + " pieces=" + to_string(row.pieces) +
           " solved=" + to_string(row.solved) + " score=" + to_string(row.score) +
           " completion=" + to_string(completion);
}

vector<string> engine::summaryLines(const Registry &registry) {
    int solved = 0;
    int aligned = 0;
    int twisted = 0;
    int misplaced = 0;
    int placed = 0;
    int hints = 0;
    int moves = 0;
    int turns = 0;
    int score = 0;
    for (const auto &entry : registry.pieces) {
        const Piece &piece = entry.second;
        string state = pieceState(piece);
        if (state == "solved") solved += 1;
        else if (state == "aligned") aligned += 1;
        else if (state == "twisted") twisted += 1;
        else if (state != "pending") misplaced += 1;
        if (piece.slot > 0) placed += 1;
        hints += piece.hints;
        moves += piece.moves;
        turns += piece.turns;
        score += pieceScore(piece);
    }
    return {"SUMMARY pieces=" + to_string(registry.size()) + " placed=" + to_string(placed) +
            " solved=" + to_string(solved) + " aligned=" + to_string(aligned) + " twisted=" +
            to_string(twisted) + " misplaced=" + to_string(misplaced) + " hints=" + to_string(hints) +
            " moves=" + to_string(moves) + " turns=" + to_string(turns) + " score=" + to_string(score)};
}

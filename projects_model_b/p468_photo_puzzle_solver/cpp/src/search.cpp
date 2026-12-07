#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::stateNameAllowed(const string &value) {
    return value == "pending" || value == "placed" || value == "solved" || value == "aligned" ||
           value == "twisted" || value == "misplaced" || value == "any";
}

bool engine::stateMatches(const Piece &piece, const string &wanted) {
    if (wanted == "any") return true;
    if (wanted == "placed") return piece.slot > 0;
    return pieceState(piece) == wanted;
}

vector<const Piece *> engine::filterPieces(const Registry &registry, const string &cat, const string &state) {
    vector<const Piece *> selected;
    for (const auto &entry : registry.pieces) {
        const Piece &piece = entry.second;
        if (!cat.empty() && piece.cat != cat) continue;
        if (!state.empty() && !stateMatches(piece, state)) continue;
        selected.push_back(&piece);
    }
    sort(selected.begin(), selected.end(), [](const Piece *a, const Piece *b) { return a->id < b->id; });
    return selected;
}

vector<Row> engine::leaderboardRows(const Registry &registry, int limit) {
    unordered_map<string, Row> groups;
    for (const auto &entry : registry.pieces) {
        const Piece &piece = entry.second;
        Row &row = groups[piece.cat];
        row.cat = piece.cat;
        row.pieces += 1;
        if (pieceState(piece) == "solved") row.solved += 1;
        row.score += pieceScore(piece);
    }
    vector<Row> rows;
    for (const auto &entry : groups) rows.push_back(entry.second);
    sort(rows.begin(), rows.end(), [](const Row &a, const Row &b) {
        if (a.score != b.score) return a.score > b.score;
        if (a.solved != b.solved) return a.solved > b.solved;
        return a.cat < b.cat;
    });
    if (static_cast<int>(rows.size()) > limit) rows.resize(static_cast<size_t>(limit));
    return rows;
}

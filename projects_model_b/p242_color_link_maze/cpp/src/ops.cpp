#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> OperationEngine::init(const vector<string> &tokens) {
    if (tokens.size() != 3) return {"ERR ARG_COUNT"};
    i64 width = 0, height = 0;
    if (!lexInt(tokens[1], 1, MAX_DIM, width) || !lexInt(tokens[2], 1, MAX_DIM, height)) {
        return {"ERR RANGE"};
    }
    registry.reset(static_cast<int>(width), static_cast<int>(height));
    journal.clear();
    ostringstream out;
    out << "OK INIT W=" << width << " H=" << height;
    return {out.str()};
}

vector<string> OperationEngine::place(const vector<string> &tokens) {
    if (tokens.size() != 5) return {"ERR ARG_COUNT"};
    int id = 0, row = 0, col = 0;
    if (!lexId(tokens[1], id)) return {"ERR ID"};
    optional<int> color = parseColor(tokens[2]);
    if (!color) return {"ERR COLOR"};
    if (!lexPos(tokens[3], row) || !lexPos(tokens[4], col)) return {"ERR SYNTAX"};
    if (!inBounds(row, col, registry.width, registry.height)) return {"ERR RANGE"};
    if (registry.find(id) != nullptr) return {"ERR DUP_ID"};
    if (registry.occupied(row, col)) return {"ERR OCCUPIED"};
    journal.record("PLACE", registry);
    registry.addBlock(makeBlock(id, *color, row, col));
    ostringstream out;
    out << "OK PLACE id=" << id << " color=" << colorName(*color)
        << " cell=" << row << "," << col;
    return {out.str()};
}

vector<string> OperationEngine::link(const vector<string> &tokens) {
    if (tokens.size() != 3) return {"ERR ARG_COUNT"};
    int first = 0, second = 0;
    if (!lexId(tokens[1], first) || !lexId(tokens[2], second)) return {"ERR ID"};
    const Block *a = registry.find(first);
    const Block *b = registry.find(second);
    if (a == nullptr || b == nullptr) return {"ERR UNKNOWN_BLOCK"};
    if (first == second) return {"ERR SELF_LINK"};
    if (a->color != b->color) return {"ERR COLOR_MISMATCH"};
    if (!adjacent(*a, *b)) return {"ERR NOT_ADJACENT"};
    int lo = min(first, second), hi = max(first, second);
    if (registry.hasLink(lo, hi)) return {"ERR DUP_LINK"};
    journal.record("LINK", registry);
    registry.addLink(makeLink(lo, hi, a->color));
    ostringstream out;
    out << "OK LINK a=" << lo << " b=" << hi << " color=" << colorName(a->color);
    return {out.str()};
}

vector<string> OperationEngine::undo() {
    string action;
    if (!journal.undo(registry, action)) return {"ERR EMPTY"};
    ostringstream out;
    out << "OK UNDO action=" << action << " remaining=" << journal.size();
    return {out.str()};
}

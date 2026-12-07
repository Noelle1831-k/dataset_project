#include "app.hpp"

using namespace std;

void Stats::reset() {
    presses = 0;
    sets = 0;
    undos = 0;
    solves = 0;
}

void History::clear() {
    entries.clear();
}

size_t History::size() const {
    return entries.size();
}

bool History::empty() const {
    return entries.empty();
}

void History::recordSet(int r, int c, int prev) {
    Entry entry;
    entry.kind = "SET";
    entry.r = r;
    entry.c = c;
    entry.prev = prev;
    entries.push_back(entry);
}

void History::recordClick(int r, int c) {
    Entry entry;
    entry.kind = "CLICK";
    entry.r = r;
    entry.c = c;
    entry.prev = 0;
    entries.push_back(entry);
}

bool History::undo(Board &board, string &kind) {
    if (entries.empty()) {
        return false;
    }
    Entry entry = entries.back();
    entries.pop_back();
    if (entry.kind == "SET") {
        board.put(entry.r, entry.c, entry.prev);
    } else {
        board.press(entry.r, entry.c);
    }
    kind = entry.kind;
    return true;
}

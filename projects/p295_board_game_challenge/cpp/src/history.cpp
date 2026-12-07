#include "app.hpp"

void History::clear() {
    frames.clear();
}

int History::depth() const {
    return static_cast<int>(frames.size());
}

bool History::push(const Board &board) {
    if (depth() >= HISTORY_CAP) {
        frames.erase(frames.begin());
    }
    frames.push_back(board);
    return true;
}

bool History::pop(Board &out) {
    if (frames.empty()) {
        return false;
    }
    out = frames.back();
    frames.pop_back();
    return true;
}

std::string History::undo(Board &board) {
    Board snap;
    if (!pop(snap)) {
        return "ERR UNDO_EMPTY";
    }
    board = snap;
    board.undos = snap.undos + 1;
    return "OK UNDO " + std::to_string(board.turn) + " " +
           std::to_string(board.energy) + " " + std::to_string(board.score);
}

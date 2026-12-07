#include "app.hpp"

namespace duel {

void record_snapshot(History &hist, const Store &st) {
    if ((int)hist.stack.size() >= HISTORY_DEPTH) {
        hist.stack.erase(hist.stack.begin());
    }
    hist.stack.push_back(snapshot(st));
}

bool undo_last(History &hist, Store &st) {
    if (hist.stack.empty()) {
        return false;
    }
    Snapshot snap = hist.stack.back();
    hist.stack.pop_back();
    restore(st, snap);
    return true;
}

int history_depth(const History &hist) {
    return (int)hist.stack.size();
}

void history_clear(History &hist) {
    hist.stack.clear();
}

std::string handle_undo(Store &st, History &hist) {
    if (!undo_last(hist, st)) {
        return "ERR UNDO_EMPTY";
    }
    return "OK UNDO " + std::to_string(history_depth(hist));
}

}

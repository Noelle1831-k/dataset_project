/* Bounded undo stack that stores full-registry snapshots. */

#include "app.hpp"

void history_init(History &history) {
    history.limit = UNDO_LIMIT;
    history.frames.clear();
}

int history_depth(const History &history) {
    return static_cast<int>(history.frames.size());
}

int history_push(History &history, const Store &store) {
    if (static_cast<int>(history.frames.size()) >= history.limit) {
        history.frames.erase(history.frames.begin());
    }
    history.frames.push_back(clone_store(store));
    return history_depth(history);
}

int history_discard(History &history) {
    if (!history.frames.empty()) {
        history.frames.pop_back();
    }
    return history_depth(history);
}

int history_undo(History &history, Store &store) {
    if (history.frames.empty()) {
        return -1;
    }
    Store frame = history.frames.back();
    history.frames.pop_back();
    restore_store(store, frame);
    return history_depth(history);
}

vector<string> handle_undo(Store &store, History &history) {
    int remaining = history_undo(history, store);
    if (remaining < 0) {
        return vector<string>{"ERR UNDO_EMPTY"};
    }
    return vector<string>{"OK UNDO " + to_string(remaining)};
}

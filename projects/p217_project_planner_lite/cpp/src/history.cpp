#include "app.hpp"

using namespace std;

History::History() {
}

void History::clear() {
    frames.clear();
}

void History::record(Store &store) {
    if ((int)frames.size() >= HISTORY_LIMIT) {
        frames.erase(frames.begin());
    }
    frames.push_back(take_snapshot(store));
}

size_t History::depth() const {
    return frames.size();
}

bool History::undo(Store &store) {
    if (frames.empty()) {
        return false;
    }
    StoreSnapshot snap = frames.back();
    frames.pop_back();
    restore_snapshot(store, snap);
    return true;
}

string cmd_undo(Store &store, History &history, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return "ERR SYNTAX";
    }
    if (!history.undo(store)) {
        return "ERR NO_UNDO";
    }
    return "OK UNDO " + to_string(store.today);
}

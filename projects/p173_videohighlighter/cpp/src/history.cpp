#include "app.hpp"

using namespace std;

History new_history() {
    History hist;
    hist.snaps = vector<Store>();
    hist.dropped = 0;
    return hist;
}

int history_depth(const History &hist) {
    return static_cast<int>(hist.snaps.size());
}

void push_history(Store &store, History &hist) {
    while (history_depth(hist) >= HISTORY_LIMIT) {
        hist.snaps.erase(hist.snaps.begin());
        hist.dropped += 1;
    }
    hist.snaps.push_back(snapshot(store));
}

vector<string> cmd_undo(Store &store, History &hist, const vector<string> &tokens) {
    vector<string> out;
    if (tokens.size() != 1) {
        out.push_back("ERR ARGS");
        return out;
    }
    if (hist.snaps.empty()) {
        out.push_back("ERR EMPTY");
        return out;
    }
    Store snap = hist.snaps.back();
    hist.snaps.pop_back();
    restore(store, snap);
    out.push_back("OK UNDO " + to_string(history_depth(hist)));
    return out;
}

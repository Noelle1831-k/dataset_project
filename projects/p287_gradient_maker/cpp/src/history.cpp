#include "app.hpp"

using namespace std;

void push_history(SnapshotList &hist, const vector<Gradient> &snap) {
    if ((int)hist.states.size() >= HISTORY_LIMIT) {
        hist.states.erase(hist.states.begin());
    }
    hist.states.push_back(snap);
}

int undo_history(Store &store, SnapshotList &hist, int k) {
    int done = 0;
    while (done < k && !hist.states.empty()) {
        restore_store(store, hist.states.back());
        hist.states.pop_back();
        done += 1;
    }
    return done;
}

vector<string> handle_undo(Store &store, SnapshotList &hist, const vector<string> &args) {
    vector<string> out;
    if (args.size() > 1) {
        out.push_back("ERR ARG");
        return out;
    }
    int k = 1;
    if (args.size() == 1) {
        if (!parse_int(args[0], k) || !in_range(k, 1, HISTORY_LIMIT)) {
            out.push_back("ERR RANGE");
            return out;
        }
    }
    int rolled = undo_history(store, hist, k);
    out.push_back("OK UNDO " + to_string(rolled));
    return out;
}

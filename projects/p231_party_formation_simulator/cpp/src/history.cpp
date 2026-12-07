#include "app.hpp"

using namespace std;

void historyReset(History &history) {
    history.frames.clear();
}

int historyDepth(const History &history) {
    return (int)history.frames.size();
}

void historyRecord(History &history, const Store &store) {
    history.frames.push_back(snapshot(store));
    while ((int)history.frames.size() > HISTORY_MAX) {
        history.frames.erase(history.frames.begin());
    }
}

int historyUndo(History &history, Store &store, int steps) {
    int restored = 0;
    while (restored < steps) {
        if (history.frames.empty()) {
            break;
        }
        vector<Hero> snap = history.frames.back();
        history.frames.pop_back();
        restoreSnapshot(store, snap);
        restored += 1;
    }
    return restored;
}

static bool parseSteps(const string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    int parsed = 0;
    for (size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > 1000) {
            return false;
        }
    }
    if (parsed < 1) {
        return false;
    }
    value = parsed;
    return true;
}

vector<string> undoCommand(Store &store, History &history,
                           const vector<string> &args) {
    vector<string> out;
    if (args.size() > 1) {
        out.push_back("ERR ARGS");
        return out;
    }
    int steps = 1;
    if (args.size() == 1) {
        int parsed = 0;
        if (!parseSteps(args[0], parsed)) {
            out.push_back("ERR ARGS");
            return out;
        }
        steps = parsed;
    }
    int restored = historyUndo(history, store, steps);
    out.push_back("OK UNDO " + to_string(restored) + " " + to_string(store.heroes.size()));
    return out;
}

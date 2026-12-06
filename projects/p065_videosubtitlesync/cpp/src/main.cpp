#include "app.hpp"

using namespace std;

vector<string> dispatch(Store &store, UndoLog &log, const vector<string> &parts) {
    vector<string> out;
    string command = parts[0];
    vector<string> args(parts.begin() + 1, parts.end());
    if (command == "LOAD") {
        out.push_back(doLoad(store, log, args));
    } else if (command == "CUE") {
        out.push_back(doCue(store, log, args));
    } else if (command == "SHIFT") {
        out.push_back(doShift(store, log, args));
    } else if (command == "DRIFT") {
        out.push_back(doDrift(store, log, args));
    } else if (command == "QUERY") {
        return doQuery(store, args);
    } else if (command == "STATS") {
        return doStats(store, args);
    } else if (command == "TOP") {
        return doTop(store, args);
    } else if (command == "DROP") {
        out.push_back(doDrop(store, log, args));
    } else if (command == "UNDO") {
        if (!args.empty()) {
            out.push_back("ERR ARGS");
        } else {
            out.push_back(log.undo(store));
        }
    } else if (command == "INFO") {
        const Track *best = bestTrack(store);
        if (best == NULL) {
            out.push_back("INFO 0 0 0");
        } else {
            out.push_back("INFO " + to_string(store.activeCount()) + " " + to_string(totalTimeline(store)));
        }
    } else {
        out.push_back("ERR CMD");
    }
    return out;
}

int main() {
    Store store;
    UndoLog log;
    string line;
    while (getline(cin, line)) {
        vector<string> parts;
        if (!tokenize(line, parts)) {
            continue;
        }
        if (parts.empty()) {
            continue;
        }
        if (parts[0] == "QUIT" || parts[0] == "EOF") {
            break;
        }
        vector<string> out = dispatch(store, log, parts);
        for (size_t i = 0; i < out.size(); i += 1) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}

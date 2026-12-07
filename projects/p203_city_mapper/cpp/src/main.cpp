#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

static vector<string> routeOutput(const Store &store, const string &src, const string &dst) {
    RouteResult found;
    if (!bestRoute(store, src, dst, found)) {
        return vector<string>{"ERR NO_ROUTE"};
    }
    string ids;
    for (size_t i = 0; i < found.ids.size(); i += 1) {
        if (i > 0) {
            ids += " ";
        }
        ids += to_string(found.ids[i]);
    }
    long long legs = static_cast<long long>(found.ids.size());
    return vector<string>{"ROUTE " + to_string(legs) + " " + to_string(found.dur) + " " + to_string(found.dist) + " " + ids};
}

static vector<string> dispatch(const vector<string> &tokens, Store &store, History &history) {
    const string &cmd = tokens[0];
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (cmd == "ADD") {
        if (args.size() != 5) {
            return vector<string>{"ERR BAD_ARGS"};
        }
        int mode = parseMode(args[0]);
        if (mode < 0) {
            return vector<string>{"ERR BAD_MODE"};
        }
        string src;
        string dst;
        long long dist = 0;
        long long dur = 0;
        bool okSrc = parseStop(args[1], src);
        bool okDst = parseStop(args[2], dst);
        bool okDist = parseUint(args[3], dist);
        bool okDur = parseUint(args[4], dur);
        if (!okSrc || !okDst || !okDist || !okDur) {
            return vector<string>{"ERR BAD_ARGS"};
        }
        if (dist <= 0 || dur <= 0) {
            return vector<string>{"ERR BAD_ARGS"};
        }
        return applyAdd(store, history, mode, src, dst, dist, dur);
    }
    if (cmd == "UPD") {
        if (args.size() != 3) {
            return vector<string>{"ERR BAD_ARGS"};
        }
        long long legId = 0;
        long long dist = 0;
        long long dur = 0;
        if (!parseUint(args[0], legId) || !parseUint(args[1], dist) || !parseUint(args[2], dur)) {
            return vector<string>{"ERR BAD_ARGS"};
        }
        if (legId == 0) {
            return vector<string>{"ERR BAD_ID"};
        }
        if (dist <= 0 || dur <= 0) {
            return vector<string>{"ERR BAD_ARGS"};
        }
        return applyUpdate(store, history, static_cast<int>(legId), dist, dur);
    }
    if (cmd == "DEL") {
        if (args.size() != 1) {
            return vector<string>{"ERR BAD_ARGS"};
        }
        long long legId = 0;
        if (!parseUint(args[0], legId)) {
            return vector<string>{"ERR BAD_ARGS"};
        }
        if (legId == 0) {
            return vector<string>{"ERR BAD_ID"};
        }
        return applyDelete(store, history, static_cast<int>(legId));
    }
    if (cmd == "LIST") {
        if (args.size() != 2) {
            return vector<string>{"ERR BAD_ARGS"};
        }
        int mode = parseMode(args[0]);
        if (mode < 0) {
            return vector<string>{"ERR BAD_MODE"};
        }
        long long limit = 0;
        if (!parseUint(args[1], limit)) {
            return vector<string>{"ERR BAD_ARGS"};
        }
        vector<string> rows = listLines(store, mode, limit);
        rows.push_back("END " + to_string(rows.size()));
        return rows;
    }
    if (cmd == "ROUTE") {
        if (args.size() != 2) {
            return vector<string>{"ERR BAD_ARGS"};
        }
        string src;
        string dst;
        if (!parseStop(args[0], src) || !parseStop(args[1], dst)) {
            return vector<string>{"ERR BAD_ARGS"};
        }
        if (src == dst) {
            return vector<string>{"ERR SAME_STOP"};
        }
        return routeOutput(store, src, dst);
    }
    if (cmd == "RANK") {
        if (args.size() != 2) {
            return vector<string>{"ERR BAD_ARGS"};
        }
        int mode = parseMode(args[0]);
        if (mode < 0) {
            return vector<string>{"ERR BAD_MODE"};
        }
        long long limit = 0;
        if (!parseUint(args[1], limit) || limit == 0) {
            return vector<string>{"ERR BAD_ARGS"};
        }
        return rankLines(store, mode, limit);
    }
    if (cmd == "STATS") {
        if (!args.empty()) {
            return vector<string>{"ERR BAD_ARGS"};
        }
        return statsLines(store);
    }
    if (cmd == "UNDO") {
        if (!args.empty()) {
            return vector<string>{"ERR BAD_ARGS"};
        }
        int undone = 0;
        if (!historyUndo(history, store, undone)) {
            return vector<string>{"ERR EMPTY_HISTORY"};
        }
        return vector<string>{"OK " + to_string(undone)};
    }
    return vector<string>{"ERR UNKNOWN_CMD"};
}

int main() {
    return runCli();
}

int runCli() {
    Store store;
    History history;
    ios::sync_with_stdio(false);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        vector<string> rows = dispatch(tokens, store, history);
        for (const string &row : rows) {
            cout << row << "\n";
        }
    }
    return 0;
}

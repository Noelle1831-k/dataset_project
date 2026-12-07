#include "app.hpp"

using namespace std;

vector<string> dispatch(Store &st, History &hist, const vector<string> &toks) {
    string cmd = upperWord(toks[0]);
    if (cmd == "INIT") {
        return doInit(st, hist, toks);
    }
    if (cmd == "ADD") {
        return doAdd(st, hist, toks);
    }
    if (cmd == "ACT") {
        return doAct(st, hist, toks);
    }
    if (cmd == "TICK") {
        return doTick(st, hist, toks);
    }
    if (cmd == "UNDO") {
        return doUndo(st, hist, toks);
    }
    if (cmd == "QUERY") {
        return doQuery(st, toks);
    }
    if (cmd == "RANK") {
        return doRank(st, toks);
    }
    if (cmd == "STATS") {
        return doStats(st, toks);
    }
    if (cmd == "STATE") {
        return doState(st, toks);
    }
    return vector<string>{err("UNKNOWN_CMD")};
}

int main(void) {
    ios::sync_with_stdio(false);
    Store st;
    History hist(UNDO_LIMIT);
    string line;
    while (getline(cin, line)) {
        vector<string> toks = tokenize(line);
        if (toks.empty()) {
            continue;
        }
        if (upperWord(toks[0]) == "QUIT") {
            break;
        }
        vector<string> out = dispatch(st, hist, toks);
        for (size_t i = 0; i < out.size(); i += 1) {
            cout << out[i] << "\n";
        }
    }
    cout.flush();
    return 0;
}

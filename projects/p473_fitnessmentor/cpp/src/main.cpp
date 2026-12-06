#include "app.hpp"
#include <iostream>

using namespace std;

static vector<string> CmdUndo(Store &st, const vector<string> &toks) {
    if (toks.size() != 1) {
        return vector<string>(1, "ERR BAD_ARGS");
    }
    if (!HasUndo(st)) {
        return vector<string>(1, "ERR NO_UNDO");
    }
    string kind = UndoLast(st);
    if (kind.empty()) {
        return vector<string>(1, "ERR NO_UNDO");
    }
    return vector<string>(1, "OK UNDO " + kind);
}

static vector<string> Fail(const string &code) {
    return vector<string>(1, code);
}

vector<string> Dispatch(Store &st, const vector<string> &toks) {
    const string &verb = toks[0];
    if (verb == "ADD") {
        return CmdAdd(st, toks);
    }
    if (verb == "DEL") {
        return CmdDel(st, toks);
    }
    if (verb == "USER") {
        return CmdUser(st, toks);
    }
    if (verb == "AVAIL") {
        return CmdAvail(st, toks);
    }
    if (verb == "PLAN") {
        return CmdPlan(st, toks);
    }
    if (verb == "LOG") {
        return CmdLog(st, toks);
    }
    if (verb == "UNDO") {
        return CmdUndo(st, toks);
    }
    if (verb == "RANK") {
        return CmdRank(st, toks);
    }
    if (verb == "STATS") {
        return CmdStats(st, toks);
    }
    return Fail("ERR UNKNOWN_CMD");
}

int main(void) {
    Store st;
    InitStore(st);
    string line;
    while (getline(cin, line)) {
        vector<string> toks = Tokenize(line);
        if (toks.empty()) {
            continue;
        }
        if (toks[0] == "QUIT") {
            break;
        }
        vector<string> out = Dispatch(st, toks);
        for (size_t i = 0; i < out.size(); i += 1) {
            cout << out[i] << "\n";
        }
    }
    cout.flush();
    return 0;
}

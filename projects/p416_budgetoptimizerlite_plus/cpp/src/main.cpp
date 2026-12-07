#include "app.hpp"

using namespace std;

static vector<string> handle(Store &st, const vector<string> &toks) {
    string cmd = toks[0];
    for (size_t i = 0; i < cmd.size(); i += 1) {
        cmd[i] = (char)toupper((unsigned char)cmd[i]);
    }
    vector<string> out;
    if (cmd == "ADD") {
        const char *err = doAdd(st, toks);
        out.push_back(err == NULL ? "OK ADD " + toks[1] : "ERR " + string(err));
    } else if (cmd == "UPDATE") {
        const char *err = doUpdate(st, toks);
        out.push_back(err == NULL ? "OK UPDATE " + toks[1] : "ERR " + string(err));
    } else if (cmd == "DEL") {
        const char *err = doDel(st, toks);
        out.push_back(err == NULL ? "OK DEL " + toks[1] : "ERR " + string(err));
    } else if (cmd == "LIMIT") {
        const char *err = doLimit(st, toks);
        out.push_back(err == NULL ? "OK LIMIT " + toks[1] : "ERR " + string(err));
    } else if (cmd == "UNDO") {
        long long steps = 0;
        if (toks.size() != 2 || !parseInt(toks[1], steps) || steps < 1 || steps > 100000) {
            out.push_back("ERR E_ARG");
        } else {
            out.push_back("OK UNDO " + to_string(histUndo(st, (int)steps)));
        }
    } else if (cmd == "LIST") {
        ListResult res = runList(st, toks);
        if (res.err != NULL) {
            out.push_back("ERR " + string(res.err));
        } else {
            out = res.lines;
        }
    } else if (cmd == "RANK") {
        RankResult res = runRank(st, toks);
        if (res.err != NULL) {
            out.push_back("ERR " + string(res.err));
        } else {
            out = res.lines;
        }
    } else if (cmd == "REPORT") {
        if (toks.size() != 1) {
            out.push_back("ERR E_ARG");
        } else {
            out = reportLines(st);
        }
    } else {
        out.push_back("ERR E_CMD");
    }
    return out;
}

int main(void) {
    Store st;
    string line;
    while (getline(cin, line)) {
        vector<string> toks = tokenize(line);
        if (toks.empty()) {
            continue;
        }
        string head = toks[0];
        for (size_t i = 0; i < head.size(); i += 1) {
            head[i] = (char)toupper((unsigned char)head[i]);
        }
        if (head == "QUIT") {
            break;
        }
        vector<string> out = handle(st, toks);
        for (size_t i = 0; i < out.size(); i += 1) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}

#include "app.hpp"

#include <iostream>

using namespace std;

static string handleRank(Store &data, const vector<string> &toks) {
    if (toks.size() != 3) {
        return "ERR ARGS";
    }
    string mode;
    string code;
    int k = 0;
    if (!parser::modeOrAll(toks[1], mode, code)) {
        return "ERR " + code;
    }
    if (!parser::parseInt(toks[2], 0, 1000, k, code)) {
        return "ERR " + code;
    }
    vector<Record> picked = query::select(data.all(), mode);
    return ranking::formatRank(ranking::rank(picked, k));
}

static string handleStats(Store &data, const vector<string> &toks) {
    if (toks.size() != 2) {
        return "ERR ARGS";
    }
    string mode;
    string code;
    if (!parser::modeOrAll(toks[1], mode, code)) {
        return "ERR " + code;
    }
    vector<Record> picked = query::select(data.all(), mode);
    return analytics::formatStats(picked);
}

static string dispatch(const vector<string> &toks, Store &data, History &hist) {
    string cmd = parser::cmdWord(toks[0]);
    if (cmd == "ADD") {
        return mutations::handleAdd(data, hist, toks);
    }
    if (cmd == "UPD") {
        return mutations::handleUpd(data, hist, toks);
    }
    if (cmd == "DEL") {
        return mutations::handleDel(data, hist, toks);
    }
    if (cmd == "DONE") {
        return mutations::handleDone(data, hist, toks);
    }
    if (cmd == "UNDO") {
        if (toks.size() != 1) {
            return "ERR ARGS";
        }
        int left = 0;
        if (!hist.undo(data, left)) {
            return "ERR EMPTY";
        }
        return "OK " + to_string(left);
    }
    if (cmd == "RANK") {
        return handleRank(data, toks);
    }
    if (cmd == "STATS") {
        return handleStats(data, toks);
    }
    return "ERR CMD";
}

static string run(istream &in) {
    Store data;
    History hist;
    string line;
    string out = "";
    while (getline(in, line)) {
        vector<string> toks = parser::tokenize(line);
        if (toks.empty()) {
            continue;
        }
        string word = parser::cmdWord(toks[0]);
        if (word == "QUIT" && toks.size() == 1) {
            break;
        }
        out += dispatch(toks, data, hist);
        out += "\n";
    }
    return out;
}

int main() {
    string result = run(cin);
    if (!result.empty()) {
        cout << result;
    }
    return 0;
}

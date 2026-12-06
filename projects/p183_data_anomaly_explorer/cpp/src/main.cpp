#include "app.hpp"
#include <iostream>

using namespace std;

string handleAdd(Store &store, History &hist, const vector<string> &tokens) {
    Outcome outcome = applyAdd(store, hist, tokens[1], tokens[2], tokens[3]);
    if (outcome.ok) {
        return "OK ADDED " + outcome.payload;
    }
    return outcome.payload;
}

string handleUpd(Store &store, History &hist, const vector<string> &tokens) {
    Outcome outcome = applyUpd(store, hist, tokens[1], tokens[2]);
    if (outcome.ok) {
        return "OK UPDATED " + outcome.payload;
    }
    return outcome.payload;
}

string handleDel(Store &store, History &hist, const vector<string> &tokens) {
    Outcome outcome = applyDel(store, hist, tokens[1]);
    if (outcome.ok) {
        return "OK DELETED " + outcome.payload;
    }
    return outcome.payload;
}

string handleUndo(Store &store, History &hist) {
    string pid;
    if (!undoLast(store, hist, pid)) {
        return "ERR UNDO";
    }
    return "OK UNDONE " + pid;
}

string handleRange(Store &store, const vector<string> &tokens) {
    if (!validMetric(tokens[1])) {
        return "ERR ID";
    }
    long long lo = 0;
    long long hi = 0;
    if (!parseInteger(tokens[2], lo) || !parseInteger(tokens[3], hi)) {
        return "ERR ARG";
    }
    if (!inValueRange(lo) || !inValueRange(hi) || !boundsOk(lo, hi)) {
        return "ERR ARG";
    }
    vector<Point> rows = rangeScan(store, tokens[1], lo, hi);
    string text = "LIST " + to_string(rows.size());
    for (size_t i = 0; i < rows.size(); i += 1) {
        text += "\nITEM " + rows[i].id + " " + to_string(rows[i].value);
    }
    return text;
}

string handleScan(Store &store, const vector<string> &tokens) {
    long long bp = 0;
    long long k = 0;
    if (!validMetric(tokens[1]) || !parseBp(tokens[2], bp) || !parseCount(tokens[3], k)) {
        return "ERR ARG";
    }
    long long total = 0;
    vector<RankRow> rows;
    scanAnomalies(store, tokens[1], bp, k, total, rows);
    string text = "ANOM " + to_string(total);
    for (size_t i = 0; i < rows.size(); i += 1) {
        text += "\nITEM " + rows[i].id + " " + to_string(rows[i].value);
        text += " " + to_string(rows[i].dev) + " " + to_string(rows[i].score);
    }
    return text;
}

string handleTop(Store &store, const vector<string> &tokens) {
    long long k = 0;
    if (!validMetric(tokens[1]) || !parseCount(tokens[2], k)) {
        return "ERR ARG";
    }
    vector<RankRow> rows = rankTop(store, tokens[1], k);
    string text = "TOP " + to_string(rows.size());
    for (size_t i = 0; i < rows.size(); i += 1) {
        text += "\nRANK " + to_string(i + 1) + " " + rows[i].id;
        text += " " + to_string(rows[i].value) + " " + to_string(rows[i].score);
    }
    return text;
}

string handleStats(Store &store, const vector<string> &tokens) {
    if (!validMetric(tokens[1])) {
        return "ERR ID";
    }
    Stats stats = describe(store, tokens[1]);
    return formatStats(stats);
}

string dispatch(Store &store, History &hist, const vector<string> &tokens) {
    const string &cmd = tokens[0];
    if (cmd == "ADD") {
        if (tokens.size() != 4) {
            return "ERR SYNTAX";
        }
        return handleAdd(store, hist, tokens);
    }
    if (cmd == "UPD") {
        if (tokens.size() != 3) {
            return "ERR SYNTAX";
        }
        return handleUpd(store, hist, tokens);
    }
    if (cmd == "DEL") {
        if (tokens.size() != 2) {
            return "ERR SYNTAX";
        }
        return handleDel(store, hist, tokens);
    }
    if (cmd == "UNDO") {
        if (tokens.size() != 1) {
            return "ERR SYNTAX";
        }
        return handleUndo(store, hist);
    }
    if (cmd == "RANGE") {
        if (tokens.size() != 4) {
            return "ERR SYNTAX";
        }
        return handleRange(store, tokens);
    }
    if (cmd == "SCAN") {
        if (tokens.size() != 4) {
            return "ERR SYNTAX";
        }
        return handleScan(store, tokens);
    }
    if (cmd == "TOP") {
        if (tokens.size() != 3) {
            return "ERR SYNTAX";
        }
        return handleTop(store, tokens);
    }
    if (cmd == "STATS") {
        if (tokens.size() != 2) {
            return "ERR SYNTAX";
        }
        return handleStats(store, tokens);
    }
    return "ERR CMD";
}

int main(void) {
    Store store = newStore();
    History hist = newHistory();
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        cout << dispatch(store, hist, tokens) << "\n";
    }
    return 0;
}

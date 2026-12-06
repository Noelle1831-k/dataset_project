#include "app.hpp"

#include <iostream>

using namespace std;

static void cmdAdd(Store &store, const vector<string> &tokens) {
    string code = applyAdd(store, tokens);
    if (!code.empty()) {
        cout << "ERR " << code << "\n";
        return;
    }
    cout << "OK ADD " << tokens[1] << "\n";
}

static void cmdUpdate(Store &store, const vector<string> &tokens) {
    string code = applyUpdate(store, tokens);
    if (!code.empty()) {
        cout << "ERR " << code << "\n";
        return;
    }
    cout << "OK UPDATE " << tokens[1] << "\n";
}

static void cmdDelete(Store &store, const vector<string> &tokens) {
    string code = applyDelete(store, tokens);
    if (!code.empty()) {
        cout << "ERR " << code << "\n";
        return;
    }
    cout << "OK DEL " << tokens[1] << "\n";
}

static void cmdList(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        cout << "ERR E_ARGS\n";
        return;
    }
    const string &cons = tokens[1];
    if (cons != "*" && !validToken(cons, CONS_MAX_LEN)) {
        cout << "ERR E_ARGS\n";
        return;
    }
    long long low = 0;
    long long high = 0;
    if (!parseIntStrict(tokens[2], low) || !parseIntStrict(tokens[3], high)) {
        cout << "ERR E_ARGS\n";
        return;
    }
    vector<Star> rows = listRange(store, cons, low, high);
    cout << "COUNT " << rows.size() << "\n";
    for (size_t i = 0; i < rows.size(); i += 1) {
        const Star &star = rows[i];
        cout << "STAR " << star.sid << " " << star.name << " " << star.mag
             << " " << star.ra << " " << star.dec << " " << star.cons << "\n";
    }
}

static void cmdRank(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        cout << "ERR E_ARGS\n";
        return;
    }
    long long k = 0;
    if (!parseIntStrict(tokens[1], k)) {
        cout << "ERR E_ARGS\n";
        return;
    }
    if (k < 0 || k > 10000) {
        cout << "ERR E_DOMAIN\n";
        return;
    }
    const string &key = tokens[2];
    if (!rankKeyKnown(key)) {
        cout << "ERR E_PARAM\n";
        return;
    }
    vector<Star> rows = topK(store, k, key);
    cout << "RANK " << rows.size() << "\n";
    for (size_t i = 0; i < rows.size(); i += 1) {
        cout << "RANK " << (i + 1) << " " << rows[i].sid << " "
             << rankKeyValue(rows[i], key) << "\n";
    }
}

static void cmdZoom(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 5) {
        cout << "ERR E_ARGS\n";
        return;
    }
    long long box[4];
    for (size_t i = 0; i < 4; i += 1) {
        if (!parseIntStrict(tokens[i + 1], box[i])) {
            cout << "ERR E_ARGS\n";
            return;
        }
    }
    if (box[0] < 0 || box[1] > 360000 || box[2] < -90000 || box[3] > 90000) {
        cout << "ERR E_DOMAIN\n";
        return;
    }
    string label;
    long long count = zoomBox(store, box[0], box[1], box[2], box[3], label);
    cout << "ZOOM " << count << " " << label << "\n";
}

static void cmdStats(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        cout << "ERR E_ARGS\n";
        return;
    }
    const string &cons = tokens[1];
    if (cons != "*" && !validToken(cons, CONS_MAX_LEN)) {
        cout << "ERR E_ARGS\n";
        return;
    }
    Stats stats = summarize(store, cons);
    cout << "STATS " << stats.count << " " << stats.total << " "
         << stats.mean << " " << stats.median << " "
         << stats.brightest << " " << stats.faintest << "\n";
}

static void cmdUndo(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        cout << "ERR E_ARGS\n";
        return;
    }
    long long count = 0;
    if (!parseIntStrict(tokens[1], count)) {
        cout << "ERR E_ARGS\n";
        return;
    }
    if (count < 0 || count > 100000) {
        cout << "ERR E_DOMAIN\n";
        return;
    }
    long long applied = undoJournal(store, count);
    cout << "UNDO " << applied << " " << journalPending(store) << "\n";
}

bool dispatchLine(Store &store, const string &line) {
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) {
        return true;
    }
    const string &head = tokens[0];
    if (head == "QUIT") {
        return false;
    }
    if (head == "ADD") {
        cmdAdd(store, tokens);
    } else if (head == "UPDATE") {
        cmdUpdate(store, tokens);
    } else if (head == "DEL") {
        cmdDelete(store, tokens);
    } else if (head == "LIST") {
        cmdList(store, tokens);
    } else if (head == "RANK") {
        cmdRank(store, tokens);
    } else if (head == "ZOOM") {
        cmdZoom(store, tokens);
    } else if (head == "STATS") {
        cmdStats(store, tokens);
    } else if (head == "UNDO") {
        cmdUndo(store, tokens);
    } else {
        cout << "ERR E_CMD\n";
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    Store store;
    string line;
    bool running = true;
    while (running && getline(cin, line)) {
        if (line.empty()) {
            continue;
        }
        running = dispatchLine(store, line);
    }
    return 0;
}

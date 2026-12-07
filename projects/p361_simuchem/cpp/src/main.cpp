#include "app.hpp"

static void emit(const string &text) {
    cout << text << "\n";
}

static void handleSpecies(Store &st, History &hist, const vector<string> &toks) {
    if (toks.size() != 6) {
        emit("ERR BADARG");
        return;
    }
    if (!validId(toks[1])) {
        emit("ERR BADARG");
        return;
    }
    long long atoms = 0;
    long long bond = 0;
    long long entropy = 0;
    long long barrier = 0;
    if (!parseBounded(toks[2], 1, 999, atoms)) {
        emit("ERR BADARG");
        return;
    }
    if (!parseBounded(toks[3], 0, 100000, bond)) {
        emit("ERR BADARG");
        return;
    }
    if (!parseBounded(toks[4], 0, 10000, entropy)) {
        emit("ERR BADARG");
        return;
    }
    if (!parseBounded(toks[5], 0, 100000, barrier)) {
        emit("ERR BADARG");
        return;
    }
    if (!canAddSpecies(st, toks[1])) {
        emit("ERR LIMIT");
        return;
    }
    Species previous;
    bool hadPrevious = false;
    registerSpecies(st, toks[1], (int)atoms, (int)bond, (int)entropy, (int)barrier,
                    previous, hadPrevious);
    const Species *prevPtr = NULL;
    if (hadPrevious) {
        prevPtr = &previous;
    }
    recordSpeciesChange(hist, toks[1], prevPtr);
    emit("OK SPECIES " + toks[1]);
}

static void handleRun(Store &st, History &hist, const vector<string> &toks) {
    if (toks.size() != 6) {
        emit("ERR BADARG");
        return;
    }
    if (!validId(toks[1]) || !validId(toks[2])) {
        emit("ERR BADARG");
        return;
    }
    long long temp = 0;
    long long pressure = 0;
    long long factor = 0;
    if (!parseBounded(toks[3], 0, 2000, temp)) {
        emit("ERR BADARG");
        return;
    }
    if (!parseBounded(toks[4], 1, 10000, pressure)) {
        emit("ERR BADARG");
        return;
    }
    if (!parseBounded(toks[5], 0, 1000, factor)) {
        emit("ERR BADARG");
        return;
    }
    RunRecord rec;
    int status = simulateRun(st, toks[1], toks[2], (int)temp, (int)pressure, (int)factor, rec);
    if (status == 1) {
        emit("ERR NOENT");
        return;
    }
    if (status == 2) {
        emit("ERR LIMIT");
        return;
    }
    recordRunChange(hist, rec);
    emit("OK RUN " + to_string(rec.runId));
}

static void handleUndo(Store &st, History &hist, const vector<string> &toks) {
    if (toks.size() != 1) {
        emit("ERR BADARG");
        return;
    }
    if (historyDepth(hist) == 0) {
        emit("ERR EMPTY");
        return;
    }
    string kind;
    if (!undoLast(st, hist, kind)) {
        emit("ERR EMPTY");
        return;
    }
    emit("OK UNDO " + kind);
}

static void handleShow(Store &st, const vector<string> &toks) {
    if (toks.size() != 2) {
        emit("ERR BADARG");
        return;
    }
    long long runId = 0;
    if (!parseIntStrict(toks[1], runId)) {
        emit("ERR BADARG");
        return;
    }
    RunRecord *rec = findRun(st, (int)runId);
    if (rec == NULL) {
        emit("ERR NOENT");
        return;
    }
    emit(formatRun(*rec));
}

static void handleList(Store &st, const vector<string> &toks) {
    if (toks.size() > 2) {
        emit("ERR BADARG");
        return;
    }
    bool hasFilter = toks.size() == 2;
    vector<RunRecord> rows;
    string err;
    if (!filterQuery(st, hasFilter, hasFilter ? toks[1] : string(""), rows, err)) {
        emit("ERR " + err);
        return;
    }
    emit("COUNT " + to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); i += 1) {
        emit(formatRun(rows[i]));
    }
}

static void handleTop(Store &st, const vector<string> &toks) {
    if (toks.size() != 3) {
        emit("ERR BADARG");
        return;
    }
    long long k = 0;
    string key;
    if (!parseBounded(toks[1], 1, 1000, k)) {
        emit("ERR BADARG");
        return;
    }
    if (!parseKey(toks[2], key)) {
        emit("ERR BADARG");
        return;
    }
    vector<RankEntry> entries = topK(st, (int)k, key);
    emit("TOP " + to_string(entries.size()));
    for (size_t i = 0; i < entries.size(); i += 1) {
        emit("RANK " + to_string(entries[i].position) + " " + to_string(entries[i].runId) +
             " " + to_string(entries[i].value));
    }
}

static void handleStats(Store &st, const vector<string> &toks) {
    if (toks.size() != 1) {
        emit("ERR BADARG");
        return;
    }
    Stats stats = collectStats(st);
    vector<string> lines;
    formatStats(stats, lines);
    for (size_t i = 0; i < lines.size(); i += 1) {
        emit(lines[i]);
    }
}

static void handleReset(Store &st, History &hist, const vector<string> &toks) {
    if (toks.size() != 1) {
        emit("ERR BADARG");
        return;
    }
    storeReset(st);
    historyClear(hist);
    emit("OK RESET");
}

static bool dispatch(Store &st, History &hist, const string &line) {
    vector<string> toks = tokenize(line);
    if (toks.size() == 0) {
        return true;
    }
    string cmd = toks[0];
    for (size_t i = 0; i < cmd.size(); i += 1) {
        if (cmd[i] >= 'a' && cmd[i] <= 'z') {
            cmd[i] = (char)(cmd[i] - 32);
        }
    }
    if (cmd == "QUIT" || cmd == "EXIT") {
        return false;
    }
    if (cmd == "SPECIES") {
        handleSpecies(st, hist, toks);
    } else if (cmd == "RUN") {
        handleRun(st, hist, toks);
    } else if (cmd == "UNDO") {
        handleUndo(st, hist, toks);
    } else if (cmd == "SHOW") {
        handleShow(st, toks);
    } else if (cmd == "LIST") {
        handleList(st, toks);
    } else if (cmd == "TOP") {
        handleTop(st, toks);
    } else if (cmd == "STATS") {
        handleStats(st, toks);
    } else if (cmd == "RESET") {
        handleReset(st, hist, toks);
    } else {
        emit("ERR BADARG");
    }
    return true;
}

int main(void) {
    Store store;
    History hist;
    storeInit(store);
    historyInit(hist);
    string line;
    while (getline(cin, line)) {
        if (isSpaceLine(line)) {
            continue;
        }
        if (!dispatch(store, hist, line)) {
            break;
        }
    }
    return 0;
}

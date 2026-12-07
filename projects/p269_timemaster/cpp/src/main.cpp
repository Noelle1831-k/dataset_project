#include "app.hpp"

#include <iostream>

using namespace std;

static vector<string> handleReport(State &st, const vector<Entry> &stack,
                                   const vector<string> &toks) {
    vector<string> lines;
    if (toks.size() < 2) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    const string &mode = toks[1];
    if (mode == "LIST") {
        if (toks.size() != 3) {
            lines.push_back("ERR ARGS");
            return lines;
        }
        if (!parseTagFilter(toks[2])) {
            lines.push_back("ERR TAG");
            return lines;
        }
        return listReport(st, toks[2]);
    }
    if (mode == "RANK") {
        if (toks.size() != 3) {
            lines.push_back("ERR ARGS");
            return lines;
        }
        int k = 0;
        if (!parseInteger(toks[2], 1, 1000, k)) {
            lines.push_back("ERR K");
            return lines;
        }
        return rankReport(st, k);
    }
    if (mode == "STATS") {
        if (toks.size() != 2) {
            lines.push_back("ERR ARGS");
            return lines;
        }
        lines.push_back(statsReport(st));
        return lines;
    }
    if (mode == "TAGS") {
        if (toks.size() != 2) {
            lines.push_back("ERR ARGS");
            return lines;
        }
        return tagsReport(st);
    }
    if (mode == "STATE") {
        if (toks.size() != 2) {
            lines.push_back("ERR ARGS");
            return lines;
        }
        lines.push_back(summarizeState(st, historyDepth(stack)));
        return lines;
    }
    lines.push_back("ERR MODE");
    return lines;
}

static vector<string> dispatch(bool &hasState, State &st, vector<Entry> &stack,
                               const vector<string> &toks, bool &stop) {
    vector<string> lines;
    const string &cmd = toks[0];
    vector<string> args(toks.begin() + 1, toks.end());
    if (cmd == "QUIT") {
        stop = true;
        lines.push_back("BYE");
        return lines;
    }
    if (cmd == "INIT") {
        if (args.size() != 1) {
            lines.push_back("ERR ARGS");
            return lines;
        }
        int cap = 0;
        if (!parseInteger(args[0], 1, 1440, cap)) {
            lines.push_back("ERR INIT_CAP");
            return lines;
        }
        st = newState(cap);
        hasState = true;
        clearHistory(stack);
        char buffer[32];
        snprintf(buffer, sizeof(buffer), "OK INIT %d", cap);
        lines.push_back(string(buffer));
        return lines;
    }
    if (!hasState) {
        lines.push_back("ERR NO_INIT");
        return lines;
    }
    if (cmd == "ADD") {
        return addTask(st, stack, args);
    }
    if (cmd == "UPDATE") {
        return updateTask(st, stack, args);
    }
    if (cmd == "DEL") {
        return deleteTask(st, stack, args);
    }
    if (cmd == "STEP") {
        return stepDays(st, stack, args);
    }
    if (cmd == "UNDO") {
        if (args.size() != 0) {
            lines.push_back("ERR ARGS");
            return lines;
        }
        return undoHistory(st, stack);
    }
    if (cmd == "REPORT") {
        return handleReport(st, stack, toks);
    }
    lines.push_back("ERR SYNTAX");
    return lines;
}

int main(void) {
    bool hasState = false;
    bool stop = false;
    State st = newState(1);
    vector<Entry> stack;
    string line;
    while (getline(cin, line)) {
        if (isBlank(line)) {
            continue;
        }
        vector<string> toks = tokenize(line);
        if (toks.empty()) {
            continue;
        }
        vector<string> lines = dispatch(hasState, st, stack, toks, stop);
        for (size_t i = 0; i < lines.size(); i++) {
            cout << lines[i] << "\n";
        }
        if (stop) {
            break;
        }
    }
    return 0;
}

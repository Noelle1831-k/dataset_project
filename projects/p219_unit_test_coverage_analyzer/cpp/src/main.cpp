#include "app.hpp"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

static vector<string> handle(Store &store, Journal &journal, const vector<string> &tokens) {
    vector<string> lines;
    const string &verb = tokens[0];
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (verb == "FILE") {
        lines.push_back(cmdFile(store, journal, args));
    } else if (verb == "TEST") {
        lines.push_back(cmdTest(store, journal, args));
    } else if (verb == "DROP") {
        lines.push_back(cmdDrop(store, journal, args));
    } else if (verb == "UNDO") {
        if (!args.empty()) {
            lines.push_back("ERR ARGS");
        } else {
            lines.push_back(undoCommand(store, journal));
        }
    } else if (verb == "COVERAGE") {
        return coverageReport(store, args);
    } else if (verb == "GAPS") {
        return gapReport(store, args);
    } else if (verb == "RANK") {
        return rankReport(store, args);
    } else {
        lines.push_back("ERR CMD");
    }
    return lines;
}

int main() {
    ios::sync_with_stdio(false);
    Store store;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        vector<string> out = handle(store, journal, tokens);
        for (size_t i = 0; i < out.size(); i++) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}

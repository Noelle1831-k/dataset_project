#include "app.hpp"

#include <iostream>

static vector<string> execute(Store &store, History &history,
                              const vector<string> &tokens, bool &shouldQuit) {
    vector<string> lines;
    shouldQuit = false;
    string verb = tokens[0];
    for (size_t i = 0; i < verb.size(); i += 1) {
        if (verb[i] >= 'a' && verb[i] <= 'z') {
            verb[i] = static_cast<char>(verb[i] - 32);
        }
    }
    vector<string> argv(tokens.begin() + 1, tokens.end());
    if (verb == "QUIT") {
        shouldQuit = true;
        return lines;
    }
    if (verb == "ADD") {
        Trip trip;
        string error;
        if (!validateAdd(argv, trip, error)) {
            lines.push_back(error);
            return lines;
        }
        error = applyAdd(store, history, trip);
        if (!error.empty()) {
            lines.push_back(error);
            return lines;
        }
        lines.push_back("OK ADD " + trip.id);
        return lines;
    }
    if (verb == "UPDATE") {
        string error = routeUpdate(store, history, argv);
        if (!error.empty()) {
            lines.push_back(error);
            return lines;
        }
        lines.push_back("OK UPDATE " + argv[0]);
        return lines;
    }
    if (verb == "DEL") {
        string error = routeDelete(store, history, argv);
        if (!error.empty()) {
            lines.push_back(error);
            return lines;
        }
        lines.push_back("OK DEL " + argv[0]);
        return lines;
    }
    if (verb == "UNDO") {
        if (!argv.empty()) {
            lines.push_back("ERR SYNTAX");
            return lines;
        }
        string affected;
        string error;
        if (!history.undo(store, affected, error)) {
            lines.push_back(error);
            return lines;
        }
        lines.push_back("OK UNDO " + affected);
        return lines;
    }
    if (verb == "LIST") {
        string mode;
        long long value = 0;
        string error = parseFilter(argv, mode, value);
        if (!error.empty()) {
            lines.push_back(error);
            return lines;
        }
        return renderList(store, mode, value);
    }
    if (verb == "RANK") {
        return renderRank(store, argv);
    }
    if (verb == "STATS") {
        if (!argv.empty()) {
            lines.push_back("ERR SYNTAX");
            return lines;
        }
        lines.push_back(renderStats(store));
        return lines;
    }
    if (verb == "PLAN") {
        return renderPlan(store, argv);
    }
    lines.push_back("ERR SYNTAX");
    return lines;
}

int main(void) {
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens;
        if (!tokenize(line, tokens)) {
            continue;
        }
        bool shouldQuit = false;
        vector<string> lines = execute(store, history, tokens, shouldQuit);
        for (size_t i = 0; i < lines.size(); i += 1) {
            cout << lines[i] << "\n";
        }
        if (shouldQuit) {
            break;
        }
    }
    return 0;
}

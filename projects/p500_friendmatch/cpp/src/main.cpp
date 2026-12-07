#include "app.hpp"
#include <iostream>
using namespace std;

static vector<string> handleMatch(Store &store, const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 2) {
        lines.push_back("ERR ARG");
        return lines;
    }
    if (!parseId(args[0])) {
        lines.push_back("ERR ID");
        return lines;
    }
    int limit = 0;
    if (!parseInteger(args[1], limit) || limit < 1 || limit > 10) {
        lines.push_back("ERR K");
        return lines;
    }
    Profile *target = findProfile(store, args[0]);
    if (target == nullptr) {
        lines.push_back("ERR NO_USER");
        return lines;
    }
    vector<MatchResult> rows = rankMatches(store, *target, limit);
    lines.push_back("MATCH " + args[0] + " " + to_string((int)rows.size()));
    for (size_t i = 0; i < rows.size(); ++i) {
        lines.push_back("M " + to_string((int)i + 1) + " " + rows[i].id + " " +
                        to_string(rows[i].score) + " " +
                        to_string(rows[i].shared) + " " +
                        to_string(rows[i].same_city) + " " +
                        to_string(rows[i].age_gap));
    }
    lines.push_back("END");
    return lines;
}

static vector<string> handleSearch(Store &store, const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 3) {
        lines.push_back("ERR ARG");
        return lines;
    }
    vector<string> tags;
    int min_age = 0;
    int max_age = 0;
    if (!parseInterests(args[0], tags)) {
        lines.push_back("ERR INTERESTS");
        return lines;
    }
    if (!parseInteger(args[1], min_age) || !parseInteger(args[2], max_age) ||
        min_age < 0 || max_age > 120) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    if (min_age > max_age) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    vector<SearchResult> rows = searchCandidates(store, tags, min_age, max_age);
    rankSearch(rows);
    lines.push_back("SEARCH " + to_string((int)rows.size()));
    for (size_t i = 0; i < rows.size(); ++i) {
        lines.push_back("S " + to_string((int)i + 1) + " " + rows[i].id + " " +
                        to_string(rows[i].shared) + " " +
                        to_string(rows[i].age) + " " + rows[i].city);
    }
    lines.push_back("END");
    return lines;
}

int main() {
    Store store;
    History history;
    historyInit(history);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string command = tokens[0];
        vector<string> args(tokens.begin() + 1, tokens.end());
        vector<string> output;
        bool quit = false;
        if (command == "QUIT") {
            if (!args.empty()) {
                output.push_back("ERR ARG");
            } else {
                quit = true;
            }
        } else if (command == "ADD") {
            output.push_back(addProfile(store, history, args));
        } else if (command == "UPDATE") {
            output.push_back(updateProfile(store, history, args));
        } else if (command == "DELETE") {
            output.push_back(deleteProfile(store, history, args));
        } else if (command == "MATCH") {
            output = handleMatch(store, args);
        } else if (command == "SEARCH") {
            output = handleSearch(store, args);
        } else if (command == "UNDO") {
            string action;
            if (!args.empty()) {
                output.push_back("ERR ARG");
            } else if (historyUndo(history, store, action)) {
                output.push_back("OK UNDO " + action);
            } else {
                output.push_back("ERR NO_HISTORY");
            }
        } else if (command == "STATS") {
            if (!args.empty()) {
                output.push_back("ERR ARG");
            } else {
                output.push_back(computeStats(store));
            }
        } else {
            output.push_back("ERR CMD");
        }
        for (size_t i = 0; i < output.size(); ++i) {
            cout << output[i] << "\n";
        }
        if (quit) {
            break;
        }
    }
    return 0;
}

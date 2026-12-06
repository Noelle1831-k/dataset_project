#include <iostream>

#include "app.hpp"

using namespace std;

static string handleRecommend(Catalog &catalog, const vector<string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS REC";
    }
    if (!isIdentifier(args[0])) {
        return "ERR ARG REC";
    }
    long long limit = 0;
    if (!parseInteger(args[1], limit)) {
        return "ERR ARG REC";
    }
    if (limit < 1 || limit > 50) {
        return "ERR RANGE k";
    }
    return recommend(catalog, args[0], static_cast<int>(limit));
}

static string handleList(Catalog &catalog, const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS LIST";
    }
    if (!isIdentifier(args[0])) {
        return "ERR ARG LIST";
    }
    return listTopic(catalog, args[0]);
}

int main() {
    Catalog catalog = makeCatalog();
    History hist;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string command = upperOf(tokens[0]);
        vector<string> args(tokens.begin() + 1, tokens.end());
        string result;
        bool quit = false;
        if (command == "ADD" || command == "DEL" || command == "PREF" || command == "TOUCH" || command == "TICK") {
            historyBegin(hist, catalog, command);
            if (command == "ADD") {
                result = cmdAdd(catalog, args);
            } else if (command == "DEL") {
                result = cmdDel(catalog, args);
            } else if (command == "PREF") {
                result = cmdPref(catalog, args);
            } else if (command == "TOUCH") {
                result = cmdTouch(catalog, args);
            } else {
                result = cmdTick(catalog, args);
            }
            if (result.rfind("OK ", 0) != 0) {
                historyAbort(hist);
            }
        } else if (command == "REC") {
            result = handleRecommend(catalog, args);
        } else if (command == "LIST") {
            result = handleList(catalog, args);
        } else if (command == "STATS") {
            if (!args.empty()) {
                result = "ERR ARGS STATS";
            } else {
                result = formatStats(catalog);
            }
        } else if (command == "UNDO") {
            if (!args.empty()) {
                result = "ERR ARGS UNDO";
            } else {
                result = historyUndo(hist, catalog);
            }
        } else if (command == "QUIT") {
            quit = true;
        } else {
            result = "ERR CMD " + command;
        }
        if (quit) {
            break;
        }
        cout << result << "\n";
    }
    return 0;
}

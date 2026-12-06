#include "app.hpp"

using namespace std;

static const char *SYNTAX = "ERR SYNTAX";

static vector<string> okLine(const string &text) {
    vector<string> lines;
    lines.push_back(text);
    return lines;
}

vector<string> dispatch(Store &store, const vector<string> &tokens) {
    string command = commandOf(tokens);
    if (command == "SOURCE") {
        if (tokens.size() != 4) {
            return okLine(SYNTAX);
        }
        string error = applySource(store, tokens[1], tokens[2], tokens[3]);
        if (!error.empty()) {
            return okLine(error);
        }
        return okLine("OK SOURCE " + tokens[1]);
    }
    if (command == "TARGET") {
        if (tokens.size() != 3) {
            return okLine(SYNTAX);
        }
        string error = applyTarget(store, tokens[1], tokens[2]);
        if (!error.empty()) {
            return okLine(error);
        }
        return okLine("OK TARGET " + tokens[1]);
    }
    if (command == "BOOK") {
        if (tokens.size() != 3) {
            return okLine(SYNTAX);
        }
        string error = applyBook(store, tokens[1], tokens[2]);
        if (!error.empty()) {
            return okLine(error);
        }
        return okLine("OK BOOK " + tokens[1]);
    }
    if (command == "UNBOOK") {
        if (tokens.size() != 3) {
            return okLine(SYNTAX);
        }
        string error = applyUnbook(store, tokens[1], tokens[2]);
        if (!error.empty()) {
            return okLine(error);
        }
        return okLine("OK UNBOOK " + tokens[1]);
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            return okLine(SYNTAX);
        }
        string op;
        string id;
        if (!historyUndo(store, op, id)) {
            return okLine("ERR STATE");
        }
        return okLine("OK UNDO " + op + " " + id);
    }
    if (command == "GET") {
        if (tokens.size() != 2) {
            return okLine(SYNTAX);
        }
        return showLines(store, tokens[1]);
    }
    if (command == "LIST") {
        if (tokens.size() > 2) {
            return okLine(SYNTAX);
        }
        if (tokens.size() == 2) {
            return filterLines(store, tokens[1]);
        }
        return listLines(store, "", false);
    }
    if (command == "TOP") {
        if (tokens.size() != 2) {
            return okLine(SYNTAX);
        }
        return topLines(store, tokens[1]);
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            return okLine(SYNTAX);
        }
        return statsLines(store);
    }
    return okLine(SYNTAX);
}

int main() {
    Store store;
    storeInit(store);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (commandOf(tokens) == "QUIT") {
            if (tokens.size() == 1) {
                break;
            }
            cout << SYNTAX << "\n";
            continue;
        }
        vector<string> lines = dispatch(store, tokens);
        for (size_t i = 0; i < lines.size(); i += 1) {
            cout << lines[i] << "\n";
        }
    }
    return 0;
}

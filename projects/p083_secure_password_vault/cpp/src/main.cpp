#include "app.hpp"

static string upperAscii(const string &text) {
    string result = text;
    for (size_t index = 0; index < result.size(); index += 1) {
        char ch = result[index];
        if (ch >= 'a' && ch <= 'z') {
            result[index] = static_cast<char>(ch - 32);
        }
    }
    return result;
}

vector<string> dispatch(Store &store, History &history, const vector<string> &tokens) {
    string command = upperAscii(tokens[0]);
    if (command == "VAULT") {
        return vaultNew(store, history, tokens);
    }
    if (command == "ADD") {
        return addEntry(store, history, tokens);
    }
    if (command == "EDIT") {
        return editEntry(store, history, tokens);
    }
    if (command == "DEL") {
        return deleteEntry(store, history, tokens);
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            return vector<string>(1, "ERR ARG");
        }
        return undoLast(store, history);
    }
    if (command == "SEARCH") {
        return searchEntries(store, tokens);
    }
    if (command == "RANK") {
        return rankEntries(store, tokens);
    }
    if (command == "STATS") {
        return statsLine(store, tokens);
    }
    if (command == "GEN") {
        return genPassword(store, tokens);
    }
    return vector<string>(1, "ERR CMD");
}

int main() {
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string keyword = upperAscii(tokens[0]);
        if (keyword == "QUIT" || keyword == "EOF") {
            break;
        }
        vector<string> replies = dispatch(store, history, tokens);
        for (size_t index = 0; index < replies.size(); index += 1) {
            cout << replies[index] << "\n";
        }
    }
    return 0;
}

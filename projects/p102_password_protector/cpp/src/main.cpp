#include "app.hpp"
#include <iostream>

using namespace std;

namespace {
const int MAX_ID = 1000000;

vector<string> listCommand(Vault &vault, const vector<string> &tokens) {
    vector<string> lines;
    if (tokens.size() > 3) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    int minScore = 0;
    if (tokens.size() >= 2) {
        if (!parseIntToken(tokens[1], 0, 100, minScore)) {
            lines.push_back("ERR ARG");
            return lines;
        }
    }
    const string *prefix = NULL;
    if (tokens.size() == 3) {
        if (!isToken(tokens[2])) {
            lines.push_back("ERR ARG");
            return lines;
        }
        prefix = &tokens[2];
    }
    return listAccounts(vault, minScore, prefix);
}

vector<string> dispatch(const vector<string> &tokens, Vault &vault, History &history) {
    vector<string> lines;
    string command = tokens[0];
    if (command == "ADD") {
        lines.push_back(addAccount(vault, history, tokens));
        return lines;
    }
    if (command == "UPDATE") {
        lines.push_back(updateAccount(vault, history, tokens));
        return lines;
    }
    if (command == "DEL") {
        lines.push_back(deleteAccount(vault, history, tokens));
        return lines;
    }
    if (command == "SHOW") {
        if (tokens.size() != 2) {
            lines.push_back("ERR SYNTAX");
            return lines;
        }
        int id = 0;
        if (!parseIntToken(tokens[1], 1, MAX_ID, id)) {
            lines.push_back("ERR ARG");
            return lines;
        }
        lines.push_back(showAccount(vault, id));
        return lines;
    }
    if (command == "LIST") {
        return listCommand(vault, tokens);
    }
    if (command == "RANK") {
        return rankReport(vault, tokens);
    }
    if (command == "STATS") {
        lines.push_back(tokens.size() == 1 ? statsReport(vault) : "ERR SYNTAX");
        return lines;
    }
    if (command == "UNDO") {
        lines.push_back(rollback(vault, history, tokens));
        return lines;
    }
    lines.push_back("ERR UNKNOWN");
    return lines;
}
}

int main() {
    Vault vault;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitFields(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        vector<string> lines = dispatch(tokens, vault, history);
        for (size_t i = 0; i < lines.size(); i += 1) {
            cout << lines[i] << '\n';
        }
    }
    return 0;
}

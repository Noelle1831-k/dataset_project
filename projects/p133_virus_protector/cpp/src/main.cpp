#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

vector<string> execute(const vector<string> &tokens, Store &store, Mutations &mutations) {
    string command = tokens[0];
    size_t count = tokens.size();
    if (command == "SCAN") {
        if (count != 5) {
            return vector<string>{"ERR SYNTAX"};
        }
        if (!isValidId(tokens[1])) {
            return vector<string>{"ERR ID"};
        }
        if (!isValidName(tokens[2])) {
            return vector<string>{"ERR NAME"};
        }
        int severity = 0;
        if (!parseSeverity(tokens[3], severity)) {
            return vector<string>{"ERR SEVERITY"};
        }
        long long size = 0;
        if (!parseSize(tokens[4], size)) {
            return vector<string>{"ERR SIZE"};
        }
        return vector<string>{mutations.scan(tokens[1], tokens[2], severity, size)};
    }
    if (command == "UPDATE") {
        if (count != 4) {
            return vector<string>{"ERR SYNTAX"};
        }
        if (!isValidId(tokens[1])) {
            return vector<string>{"ERR ID"};
        }
        int severity = 0;
        if (!parseSeverity(tokens[2], severity)) {
            return vector<string>{"ERR SEVERITY"};
        }
        long long size = 0;
        if (!parseSize(tokens[3], size)) {
            return vector<string>{"ERR SIZE"};
        }
        return vector<string>{mutations.update(tokens[1], severity, size)};
    }
    if (command == "ISOLATE" || command == "PURGE") {
        if (count != 2) {
            return vector<string>{"ERR SYNTAX"};
        }
        if (!isValidId(tokens[1])) {
            return vector<string>{"ERR ID"};
        }
        if (command == "ISOLATE") {
            return vector<string>{mutations.isolate(tokens[1])};
        }
        return vector<string>{mutations.purge(tokens[1])};
    }
    if (command == "UNDO") {
        if (count > 2) {
            return vector<string>{"ERR SYNTAX"};
        }
        int steps = 1;
        if (count == 2) {
            long long parsed = 0;
            if (!parseIntStrict(tokens[1], parsed) || parsed < 1 || parsed > 100) {
                return vector<string>{"ERR UNDO_RANGE"};
            }
            steps = static_cast<int>(parsed);
        }
        return vector<string>{mutations.undo(steps)};
    }
    if (command == "AUDIT") {
        if (count < 2 || count > 3) {
            return vector<string>{"ERR SYNTAX"};
        }
        int status = parseStatusToken(tokens[1]);
        if (status < 0) {
            return vector<string>{"ERR STATUS"};
        }
        int limit = 20;
        if (count == 3 && !parseLimit(tokens[2], limit)) {
            return vector<string>{"ERR LIMIT"};
        }
        return audit(store, status, limit);
    }
    if (command == "STATS") {
        if (count != 1) {
            return vector<string>{"ERR SYNTAX"};
        }
        return vector<string>{summarize(store)};
    }
    return vector<string>{"ERR SYNTAX"};
}

int main(void) {
    Store store;
    History history;
    Mutations mutations(store, history);
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        if (tokens.size() == 1 && tokens[0] == "QUIT") {
            break;
        }
        vector<string> outputs = execute(tokens, store, mutations);
        for (size_t i = 0; i < outputs.size(); i += 1) {
            cout << outputs[i] << "\n";
        }
    }
    return 0;
}

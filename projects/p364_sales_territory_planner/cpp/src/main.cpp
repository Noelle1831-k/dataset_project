#include "app.hpp"

#include <iostream>

using namespace std;

vector<string> execute(Store &store, History &history, const string &command,
                       const vector<string> &args) {
    if (command == "ADD") {
        return vector<string>{add(store, history, args)};
    }
    if (command == "ASSIGN") {
        return vector<string>{assign(store, history, args)};
    }
    if (command == "UPDATE") {
        return vector<string>{update(store, history, args)};
    }
    if (command == "RECORD") {
        return vector<string>{record(store, history, args)};
    }
    if (command == "DELETE") {
        return vector<string>{removeTerritory(store, history, args)};
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            throw InputError("SYNTAX");
        }
        return vector<string>{undo(store, history)};
    }
    if (command == "LIST") {
        vector<string> rows = listQuery(store, args);
        rows.push_back("END LIST " + to_string(static_cast<long long>(rows.size())));
        return rows;
    }
    if (command == "RANK") {
        vector<string> rows = rankQuery(store, args);
        rows.push_back("END RANK " + to_string(static_cast<long long>(rows.size())));
        return rows;
    }
    if (command == "STATS") {
        if (!args.empty()) {
            throw InputError("SYNTAX");
        }
        return statsLines(store);
    }
    throw InputError("SYNTAX");
}

vector<string> run(const vector<string> &lines) {
    Store store;
    History history;
    vector<string> output;
    for (size_t i = 0; i < lines.size(); i += 1) {
        Decoded decoded;
        try {
            decodeCommand(lines[i], decoded);
        } catch (const InputError &error) {
            output.push_back("ERR " + error.code);
            continue;
        }
        if (decoded.blank) {
            continue;
        }
        if (decoded.command == "QUIT") {
            break;
        }
        try {
            vector<string> result = execute(store, history, decoded.command, decoded.args);
            output.insert(output.end(), result.begin(), result.end());
        } catch (const InputError &error) {
            output.push_back("ERR " + error.code);
        }
    }
    return output;
}

int main() {
    vector<string> lines;
    string line;
    while (getline(cin, line)) {
        lines.push_back(line);
    }
    vector<string> output = run(lines);
    for (size_t i = 0; i < output.size(); i += 1) {
        cout << output[i] << '\n';
    }
    return 0;
}

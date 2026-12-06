#include "app.hpp"

#include <cctype>
#include <iostream>

using namespace std;

namespace {

string toUpper(const string &text) {
    string out;
    for (size_t i = 0; i < text.size(); i += 1) {
        out.push_back(static_cast<char>(toupper(static_cast<unsigned char>(text[i]))));
    }
    return out;
}

}  // namespace

int main(void) {
    GameStore store;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string command = toUpper(tokens[0]);
        vector<string> args(tokens.begin() + 1, tokens.end());
        if (command == "QUIT") {
            break;
        }
        vector<string> out;
        if (command == "CREATE") {
            out = handleCreate(store, args);
        } else if (command == "FLIP") {
            out = handleFlip(store, args);
        } else if (command == "UNDO") {
            out = handleUndo(store, args);
        } else if (command == "STATS") {
            out = handleStats(store, args);
        } else if (command == "LIST") {
            out = handleList(store, args);
        } else if (command == "RANK") {
            out = handleRank(store, args);
        } else if (command == "REMOVE") {
            out = handleRemove(store, args);
        } else {
            out.push_back("ERR UNKNOWN");
        }
        for (size_t i = 0; i < out.size(); i += 1) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}

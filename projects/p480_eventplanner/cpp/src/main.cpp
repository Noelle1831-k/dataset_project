#include "app.hpp"

#include <cctype>
#include <iostream>

using namespace std;

static string upper_command(const string &tok) {
    string result = tok;
    for (size_t i = 0; i < result.size(); i += 1) {
        result[i] = static_cast<char>(toupper(static_cast<unsigned char>(result[i])));
    }
    return result;
}

int main(void) {
    Store store = new_store();
    History hist = new_history();
    string line;
    vector<string> out;
    while (getline(cin, line)) {
        vector<string> toks = tokenize(line);
        if (toks.empty()) {
            continue;
        }
        string command = upper_command(toks[0]);
        if (command == "QUIT") {
            break;
        }
        vector<string> lines;
        if (command == "EVENT") {
            lines = cmd_event(store, hist, toks);
        } else if (command == "VENDOR") {
            lines = cmd_vendor(store, hist, toks);
        } else if (command == "UPDATE") {
            lines = cmd_update(store, hist, toks);
        } else if (command == "REMOVE") {
            lines = cmd_remove(store, hist, toks);
        } else if (command == "UNDO") {
            lines = cmd_undo(store, hist);
        } else if (command == "PLAN") {
            lines = cmd_plan(store, toks);
        } else if (command == "RECOMMEND") {
            lines = cmd_recommend(store, toks);
        } else if (command == "QUERY") {
            lines = cmd_query(store, toks);
        } else if (command == "STATS") {
            lines = cmd_stats(store, toks);
        } else {
            lines.push_back("ERR UNKNOWN");
        }
        for (size_t i = 0; i < lines.size(); i += 1) {
            out.push_back(lines[i]);
        }
    }
    for (size_t i = 0; i < out.size(); i += 1) {
        cout << out[i] << "\n";
    }
    return 0;
}

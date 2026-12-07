#include "app.hpp"

#include <iostream>

using namespace std;

static string upper_copy(const string &text) {
    string out = text;
    for (size_t index = 0; index < out.size(); index += 1) {
        char ch = out[index];
        if (ch >= 'a' && ch <= 'z') {
            out[index] = static_cast<char>(ch - 32);
        }
    }
    return out;
}

string dispatch(State &state, History &hist, Request &req, const string &command) {
    if (command == "CREATE") {
        return mut_create(state, hist, req);
    }
    if (command == "ADD") {
        return mut_add(state, hist, req);
    }
    if (command == "SET") {
        return mut_set(state, hist, req);
    }
    if (command == "DEL") {
        return mut_delete(state, hist, req);
    }
    if (command == "RANGE") {
        return mut_range(state, hist, req);
    }
    if (command == "SHOW") {
        return show_scale(state, req);
    }
    if (command == "LIST") {
        return list_scales(state, req);
    }
    if (command == "TOP") {
        return top_scales(state, req);
    }
    if (command == "STATS") {
        return stats_report(state, req);
    }
    if (command == "UNDO") {
        return undo_command(state, hist, req);
    }
    return "ERR SYNTAX";
}

int main(void) {
    State state;
    History hist;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string command = upper_copy(tokens[0]);
        if (command == "QUIT") {
            break;
        }
        Request req;
        req.tokens = tokens;
        cout << dispatch(state, hist, req, command) << "\n";
    }
    return 0;
}

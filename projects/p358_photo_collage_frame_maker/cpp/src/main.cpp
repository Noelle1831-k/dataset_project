#include "app.hpp"

#include <iostream>

using namespace std;

string dispatch(State &state, History &hist, const string &cmd,
                const vector<string> &args) {
    if (cmd == "CANVAS") {
        return cmd_canvas(state, hist, args);
    }
    if (cmd == "IMAGE") {
        return cmd_image(state, hist, args);
    }
    if (cmd == "FRAME") {
        return cmd_frame(state, hist, args);
    }
    if (cmd == "PLACE") {
        return cmd_place(state, hist, args);
    }
    if (cmd == "GEOM") {
        return cmd_geom(state, hist, args);
    }
    if (cmd == "DROP") {
        return cmd_drop(state, hist, args);
    }
    if (cmd == "UNDO") {
        return cmd_undo(state, hist, args);
    }
    if (cmd == "LIST") {
        return cmd_list(state, args);
    }
    if (cmd == "RANK") {
        return cmd_rank(state, args);
    }
    if (cmd == "STATS") {
        return cmd_stats(state, args);
    }
    return "ERR E_CMD";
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
        if (tokens[0] == "QUIT") {
            break;
        }
        vector<string> args(tokens.begin() + 1, tokens.end());
        cout << dispatch(state, hist, tokens[0], args) << "\n";
    }
    return 0;
}

#include "app.hpp"
#include <iostream>

using namespace std;

vector<string> dispatch(Store &st, const vector<string> &tokens) {
    vector<string> out;
    const string &name = tokens[0];
    if (name == "CREATE") {
        out.push_back(cmd_create(st, tokens));
    } else if (name == "FRAME") {
        out.push_back(cmd_frame(st, tokens));
    } else if (name == "MOVE") {
        out.push_back(cmd_move(st, tokens));
    } else if (name == "RESIZE") {
        out.push_back(cmd_resize(st, tokens));
    } else if (name == "EFFECT") {
        out.push_back(cmd_effect(st, tokens));
    } else if (name == "DELETE") {
        out.push_back(cmd_delete(st, tokens));
    } else if (name == "UNDO") {
        if (tokens.size() != 1) {
            out.push_back("ERR ARG");
        } else {
            out.push_back(cmd_undo(st));
        }
    } else if (name == "LIST") {
        out = cmd_list(st, tokens);
    } else if (name == "STATS") {
        if (tokens.size() != 1) {
            out.push_back("ERR ARG");
        } else {
            out.push_back(cmd_stats(st));
        }
    } else {
        out.push_back("ERR CMD");
    }
    return out;
}

int run() {
    Store st;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() == 1) {
                break;
            }
            cout << "ERR ARG\n";
            continue;
        }
        vector<string> produced = dispatch(st, tokens);
        for (size_t i = 0; i < produced.size(); i += 1) {
            cout << produced[i] << "\n";
        }
    }
    return 0;
}

int main() {
    return run();
}

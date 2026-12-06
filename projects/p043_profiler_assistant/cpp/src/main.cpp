#include <iostream>
#include "app.hpp"

using namespace std;

vector<string> dispatch(map<string, Session> &sessions, const vector<string> &tokens) {
    const string &name = tokens[0];
    if (name == "OPEN") {
        return cmd_open(sessions, tokens);
    }
    if (name == "FRAME") {
        return cmd_frame(sessions, tokens);
    }
    if (name == "REC") {
        return cmd_rec(sessions, tokens);
    }
    if (name == "DEL") {
        return cmd_del(sessions, tokens);
    }
    if (name == "LIST") {
        return cmd_list(sessions, tokens);
    }
    if (name == "RANK") {
        return cmd_rank(sessions, tokens);
    }
    if (name == "STATS") {
        return cmd_stats(sessions, tokens);
    }
    if (name == "HOT") {
        return cmd_hot(sessions, tokens);
    }
    if (name == "UNDO") {
        return cmd_undo(sessions, tokens);
    }
    return vector<string>(1, "ERR BAD_CMD");
}

int main(void) {
    map<string, Session> sessions;
    vector<string> out;
    string line;
    while (getline(cin, line)) {
        if (is_blank(line)) {
            continue;
        }
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        vector<string> produced = dispatch(sessions, tokens);
        for (size_t i = 0; i < produced.size(); i += 1) {
            out.push_back(produced[i]);
        }
    }
    for (size_t i = 0; i < out.size(); i += 1) {
        cout << out[i] << "\n";
    }
    return 0;
}

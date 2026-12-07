#include "app.hpp"

#include <iostream>

using namespace std;

string dispatch(Store &st, History &hist, const string &word, const vector<string> &tokens) {
    if (!known_command(word)) {
        return "ERR CMD";
    }
    int need = arity_of(word);
    if ((int)tokens.size() - 1 != need) {
        return "ERR ARG";
    }
    if (word == "ADD") {
        return cmd_add(st, hist, tokens);
    }
    if (word == "OBS") {
        return cmd_obs(st, hist, tokens);
    }
    if (word == "DEL") {
        return cmd_del(st, hist, tokens);
    }
    if (word == "PREDICT") {
        return cmd_predict(st, tokens);
    }
    if (word == "RANK") {
        return cmd_rank(st, tokens);
    }
    if (word == "QUERY") {
        return cmd_query(st, tokens);
    }
    if (word == "STATS") {
        return cmd_stats(st, tokens);
    }
    return cmd_undo(st, hist);
}

int main() {
    Store st;
    History hist;
    string line;
    while (getline(cin, line)) {
        if (is_blank(line)) {
            continue;
        }
        vector<string> tokens = split_line(line);
        if (tokens.empty()) {
            continue;
        }
        string word = tokens[0];
        if (word == "QUIT") {
            break;
        }
        cout << dispatch(st, hist, word, tokens) << "\n";
    }
    return 0;
}

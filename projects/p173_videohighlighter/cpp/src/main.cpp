#include "app.hpp"

#include <iostream>

using namespace std;

static string upper_word(const string &src) {
    string out = src;
    for (size_t i = 0; i < out.size(); i += 1) {
        char ch = out[i];
        if (ch >= 'a' && ch <= 'z') {
            out[i] = static_cast<char>(ch - 32);
        }
    }
    return out;
}

vector<string> dispatch(Store &store, History &hist, const vector<string> &tokens) {
    string name = upper_word(tokens[0]);
    if (name == "CONFIG") {
        return cmd_config(store, hist, tokens);
    }
    if (name == "ADD") {
        return cmd_add(store, hist, tokens);
    }
    if (name == "UPDATE") {
        return cmd_update(store, hist, tokens);
    }
    if (name == "DEL") {
        return cmd_del(store, hist, tokens);
    }
    if (name == "UNDO") {
        return cmd_undo(store, hist, tokens);
    }
    if (name == "BUILD") {
        return cmd_build(store, tokens);
    }
    if (name == "LIST") {
        return cmd_list(store, tokens);
    }
    if (name == "STATS") {
        return cmd_stats(store, tokens);
    }
    return vector<string>(1, "ERR CMD");
}

vector<string> run_lines(const vector<string> &lines) {
    Store store = new_store();
    History hist = new_history();
    vector<string> out;
    for (size_t i = 0; i < lines.size(); i += 1) {
        vector<string> tokens = tokenize(lines[i]);
        if (tokens.empty()) {
            continue;
        }
        if (upper_word(tokens[0]) == "QUIT") {
            break;
        }
        vector<string> produced = dispatch(store, hist, tokens);
        for (size_t j = 0; j < produced.size(); j += 1) {
            out.push_back(produced[j]);
        }
    }
    return out;
}

int main(void) {
    vector<string> lines;
    string line;
    while (getline(cin, line)) {
        lines.push_back(line);
    }
    vector<string> out = run_lines(lines);
    for (size_t i = 0; i < out.size(); i += 1) {
        printf("%s\n", out[i].c_str());
    }
    return 0;
}

#include "app.hpp"

#include <iostream>

static bool rank_field(const string &field) {
    return field == "score" || field == "dist" || field == "radius" ||
           field == "moons";
}

static string handle_command(Store &state, const vector<string> &tokens) {
    const string &head = tokens[0];
    if (head == "ADD") {
        return command_add(state, tokens);
    }
    if (head == "UPDATE") {
        return command_update(state, tokens);
    }
    if (head == "DELETE") {
        return command_delete(state, tokens);
    }
    if (head == "UNDO") {
        if (tokens.size() != 1) {
            return "ARG_COUNT";
        }
        if (stack_depth(state) == 0) {
            return "NO_HISTORY";
        }
        string kind = undo(state);
        cout << "OK UNDO " << kind << "\n";
        return "";
    }
    if (head == "LIST") {
        if (tokens.size() != 2 && tokens.size() != 3) {
            return "ARG_COUNT";
        }
        if (tokens[1] != "ALL" && !valid_type(tokens[1])) {
            return "TYPE";
        }
        int max_dist = 0;
        bool has_max = false;
        if (tokens.size() == 3) {
            has_max = true;
            if (!parse_range(tokens[2], 0, 100000, max_dist)) {
                return "VALUE";
            }
        }
        vector<string> rows = list_rows(state, tokens[1], max_dist, has_max);
        for (const string &row : rows) {
            cout << row << "\n";
        }
        return "";
    }
    if (head == "TOP") {
        if (tokens.size() != 3) {
            return "ARG_COUNT";
        }
        if (!rank_field(tokens[1])) {
            return "FIELD";
        }
        int limit = 0;
        if (!parse_range(tokens[2], 1, 100, limit)) {
            return "VALUE";
        }
        vector<string> rows = top_rows(state, tokens[1], limit);
        for (const string &row : rows) {
            cout << row << "\n";
        }
        return "";
    }
    if (head == "ROUTE") {
        if (tokens.size() != 3) {
            return "ARG_COUNT";
        }
        if (!valid_id(tokens[1])) {
            return "ID";
        }
        if (find_body(state, tokens[1]) == nullptr) {
            return "NOT_FOUND";
        }
        int budget = 0;
        if (!parse_range(tokens[2], 0, 1000000, budget)) {
            return "VALUE";
        }
        vector<string> rows = route_rows(state, tokens[1], budget);
        for (const string &row : rows) {
            cout << row << "\n";
        }
        return "";
    }
    if (head == "STATS") {
        if (tokens.size() != 1) {
            return "ARG_COUNT";
        }
        vector<string> rows = stats_rows(state);
        for (const string &row : rows) {
            cout << row << "\n";
        }
        return "";
    }
    return "UNKNOWN_CMD";
}

int main() {
    Store state;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = split_tokens(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        string error = handle_command(state, tokens);
        if (!error.empty()) {
            cout << "ERR " << error << "\n";
        }
    }
    return 0;
}

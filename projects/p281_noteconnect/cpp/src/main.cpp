#include "app.hpp"

#include <iostream>

using namespace std;

vector<string> run_query(Store &store, const vector<string> &tokens) {
    if (tokens.size() < 2) {
        return vector<string>{"ERR SYNTAX"};
    }
    const string &action = tokens[1];
    if (action == "NOTE") {
        if (tokens.size() != 3) {
            return vector<string>{"ERR SYNTAX"};
        }
        int id = 0;
        if (!parse_id(tokens[2], id)) {
            return vector<string>{"ERR ID"};
        }
        return note_lines(store, id);
    }
    if (action == "LIST") {
        if (tokens.size() != 3) {
            return vector<string>{"ERR SYNTAX"};
        }
        if (tokens[2] != "*" && !valid_text(tokens[2])) {
            return vector<string>{"ERR TAG"};
        }
        return list_tag(store, tokens[2]);
    }
    if (action == "RANK") {
        if (tokens.size() != 3) {
            return vector<string>{"ERR SYNTAX"};
        }
        int limit = 0;
        if (!parse_positive(tokens[2], limit)) {
            return vector<string>{"ERR RANGE"};
        }
        return top_notes(store, limit);
    }
    if (action == "PATH") {
        if (tokens.size() != 4) {
            return vector<string>{"ERR SYNTAX"};
        }
        int first = 0;
        int second = 0;
        if (!parse_id(tokens[2], first) || !parse_id(tokens[3], second)) {
            return vector<string>{"ERR ID"};
        }
        return path_lines(store, first, second);
    }
    if (action == "SUGGEST") {
        if (tokens.size() != 4) {
            return vector<string>{"ERR SYNTAX"};
        }
        int id = 0;
        int limit = 0;
        if (!parse_id(tokens[2], id)) {
            return vector<string>{"ERR ID"};
        }
        if (!parse_positive(tokens[3], limit)) {
            return vector<string>{"ERR RANGE"};
        }
        return suggest_lines(store, id, limit);
    }
    if (action == "STATS") {
        if (tokens.size() != 2) {
            return vector<string>{"ERR SYNTAX"};
        }
        return stats_lines(store);
    }
    return vector<string>{"ERR UNKNOWN"};
}

vector<string> dispatch(Store &store, History &history, const vector<string> &tokens) {
    const string &command = tokens[0];
    if (command == "ADD" || command == "UPDATE") {
        if (tokens.size() != 5) {
            return vector<string>{"ERR SYNTAX"};
        }
        vector<string> fields(tokens.begin() + 1, tokens.end());
        int id = 0;
        int score = 0;
        string title;
        string tag;
        string error;
        if (!parse_note_fields(fields, id, title, tag, score, error)) {
            return vector<string>{error};
        }
        if (command == "ADD") {
            return vector<string>{add_note(store, history, id, title, tag, score)};
        }
        return vector<string>{update_note(store, history, id, title, tag, score)};
    }
    if (command == "DELETE") {
        if (tokens.size() != 2) {
            return vector<string>{"ERR SYNTAX"};
        }
        int id = 0;
        if (!parse_id(tokens[1], id)) {
            return vector<string>{"ERR ID"};
        }
        return vector<string>{delete_note(store, history, id)};
    }
    if (command == "LINK" || command == "UNLINK") {
        if (tokens.size() != 3) {
            return vector<string>{"ERR SYNTAX"};
        }
        int first = 0;
        int second = 0;
        if (!parse_id(tokens[1], first) || !parse_id(tokens[2], second)) {
            return vector<string>{"ERR ID"};
        }
        if (command == "LINK") {
            return vector<string>{link_notes(store, history, first, second)};
        }
        return vector<string>{unlink_notes(store, history, first, second)};
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            return vector<string>{"ERR SYNTAX"};
        }
        return vector<string>{undo(store, history)};
    }
    if (command == "QUERY") {
        return run_query(store, tokens);
    }
    return vector<string>{"ERR UNKNOWN"};
}

int main(void) {
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = split_tokens(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() == 1) {
                break;
            }
            cout << "ERR SYNTAX\n";
            continue;
        }
        vector<string> output = dispatch(store, history, tokens);
        for (size_t index = 0; index < output.size(); index += 1) {
            cout << output[index] << "\n";
        }
    }
    return 0;
}

#include "app.hpp"

#include <iostream>

using namespace std;

static string trim_line(const string &raw) {
    size_t first = raw.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return "";
    }
    size_t last = raw.find_last_not_of(" \t\r\n");
    return raw.substr(first, last - first + 1);
}

static vector<string> split_tokens(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() &&
               (line[index] == ' ' || line[index] == '\t')) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        size_t end = index;
        while (end < line.size() && line[end] != ' ' && line[end] != '\t') {
            end += 1;
        }
        tokens.push_back(line.substr(index, end - index));
        index = end;
    }
    return tokens;
}

int dispatch(const vector<string> &tokens, Store &store,
             vector<JournalEntry> &history, vector<string> &output) {
    const string &command = tokens[0];
    if (command == "ADD" || command == "UPDATE") {
        if (tokens.size() < 3) {
            output.push_back("ERR ARG");
            return 0;
        }
        int ident = 0;
        if (!parse_positive(tokens[1], ident)) {
            output.push_back("ERR ARG");
            return 0;
        }
        vector<string> note_tokens(tokens.begin() + 2, tokens.end());
        vector<int> notes;
        if (!parse_notes(note_tokens, notes)) {
            output.push_back("ERR NOTE");
            return 0;
        }
        string error;
        if (command == "ADD") {
            error = add_session(store, history, ident, notes);
        } else {
            error = update_session(store, history, ident, notes);
        }
        if (!error.empty()) {
            output.push_back("ERR " + error);
            return 0;
        }
        output.push_back("OK " + command + " " + to_string(ident) + " " +
                         to_string(notes.size()));
        return 0;
    }
    if (command == "DELETE") {
        if (tokens.size() != 2) {
            output.push_back("ERR ARG");
            return 0;
        }
        int ident = 0;
        if (!parse_positive(tokens[1], ident)) {
            output.push_back("ERR ARG");
            return 0;
        }
        string error = delete_session(store, history, ident);
        if (!error.empty()) {
            output.push_back("ERR " + error);
            return 0;
        }
        output.push_back("OK DELETE " + to_string(ident));
        return 0;
    }
    if (command == "FIND") {
        if (tokens.size() != 2) {
            output.push_back("ERR ARG");
            return 0;
        }
        int ident = 0;
        if (!parse_positive(tokens[1], ident)) {
            output.push_back("ERR ARG");
            return 0;
        }
        Session *session = lookup(store, ident);
        if (session == nullptr) {
            output.push_back("ERR NO_ID");
            return 0;
        }
        KeyResult result = analyze(session->notes);
        output.push_back("KEY " + format_key(result));
        return 0;
    }
    if (command == "RANK") {
        if (tokens.size() != 2) {
            output.push_back("ERR ARG");
            return 0;
        }
        int limit = 0;
        if (!parse_positive(tokens[1], limit)) {
            output.push_back("ERR ARG");
            return 0;
        }
        vector<KeyResult> ranked = rank_collections(store, limit);
        output.push_back("RANK " + to_string(ranked.size()));
        int position = 1;
        for (const KeyResult &item : ranked) {
            output.push_back("ITEM " + to_string(position) + " " +
                             to_string(item.ident) + " " +
                             pitch_name(item.tonic) + " " + item.mode + " " +
                             to_string(item.confidence));
            position += 1;
        }
        return 0;
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            output.push_back("ERR ARG");
            return 0;
        }
        output.push_back(stats_line(statistics(store)));
        return 0;
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            output.push_back("ERR ARG");
            return 0;
        }
        string action;
        int ident = 0;
        if (!undo(history, store, action, ident)) {
            output.push_back("ERR NO_UNDO");
            return 0;
        }
        output.push_back("UNDO " + action + " " + to_string(ident) + " " +
                         to_string(store.count()));
        return 0;
    }
    output.push_back("ERR CMD");
    return 0;
}

int main() {
    Store store;
    vector<JournalEntry> history;
    string raw;
    while (getline(cin, raw)) {
        string line = trim_line(raw);
        if (line.empty()) {
            continue;
        }
        vector<string> tokens = split_tokens(line);
        if (!tokens.empty() && tokens[0] == "QUIT") {
            break;
        }
        vector<string> output;
        dispatch(tokens, store, history, output);
        for (const string &text : output) {
            cout << text << '\n';
        }
    }
    return 0;
}

#include "app.hpp"

#include <iostream>

using namespace std;

namespace {

string upper_text(const string &text) {
    string result = "";
    for (int i = 0; i < (int)text.size(); i++) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        result.push_back(ch);
    }
    return result;
}

}  // namespace

string run_find(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR BAD_ARG";
    }
    Player *target = store.find(tokens[1]);
    if (target == nullptr) {
        return "ERR NO_ID";
    }
    int limit = 0;
    if (!parse_int(tokens[2], limit) || !in_range(limit, FIND_MIN, FIND_MAX)) {
        return "ERR BAD_ARG";
    }
    vector<Row> rows = take_top(build_candidates(store, *target), limit);
    if (rows.empty()) {
        return "OK NONE";
    }
    return find_lines(rows);
}

bool dispatch(Store &store, History &history,
              const vector<string> &tokens, string &reply) {
    string verb = upper_text(tokens[0]);
    if (verb == "ADD") {
        reply = apply_add(store, history, tokens);
        return true;
    }
    if (verb == "UPDATE") {
        reply = apply_update(store, history, tokens);
        return true;
    }
    if (verb == "DEL") {
        reply = apply_delete(store, history, tokens);
        return true;
    }
    if (verb == "BOOK") {
        reply = apply_book(store, history, tokens);
        return true;
    }
    if (verb == "FIND") {
        reply = run_find(store, tokens);
        return true;
    }
    if (verb == "UNDO") {
        if (tokens.size() != 1) {
            reply = "ERR BAD_ARG";
        } else {
            reply = history.undo(store);
        }
        return true;
    }
    if (verb == "STATS") {
        if (tokens.size() != 1) {
            reply = "ERR BAD_ARG";
        } else {
            vector<string> lines = stats_lines(store);
            reply = "";
            for (int i = 0; i < (int)lines.size(); i++) {
                if (i > 0) {
                    reply += "\n";
                }
                reply += lines[i];
            }
        }
        return true;
    }
    if (verb == "QUIT") {
        return false;
    }
    reply = "ERR UNKNOWN_CMD";
    return true;
}

int main() {
    Store store;
    History history;
    string output = "";
    string line;
    while (getline(cin, line)) {
        if (is_blank(line) || is_comment(line)) {
            continue;
        }
        vector<string> tokens = split_tokens(line);
        if (tokens.empty()) {
            continue;
        }
        string reply = "";
        if (!dispatch(store, history, tokens, reply)) {
            break;
        }
        output += reply + "\n";
    }
    if (!output.empty()) {
        cout << output;
    }
    return 0;
}

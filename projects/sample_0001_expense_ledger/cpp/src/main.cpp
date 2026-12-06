#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

static bool dispatch_command(LedgerStore& store, const vector<string>& tokens, vector<string>& out) {
    const string& cmd = tokens[0];
    if (cmd == "QUIT") {
        if (tokens.size() != 1) {
            out.push_back("ERR BAD_ARG");
            return false;
        }
        return true;
    }
    if (cmd == "BUDGET") {
        ll cents = 0;
        if (tokens.size() != 3 || !parse_pos_ll(tokens[2], cents)) {
            out.push_back("ERR BAD_ARG");
            return false;
        }
        cmd_set_budget(store, tokens[1], cents, out);
        return false;
    }
    if (cmd == "ADD") {
        ll cents = 0;
        if (tokens.size() != 4 || !parse_pos_ll(tokens[2], cents)) {
            out.push_back("ERR BAD_ARG");
            return false;
        }
        cmd_add_expense(store, tokens[1], cents, tokens[3], out);
        return false;
    }
    if (cmd == "DEL") {
        ll eid = 0;
        if (tokens.size() != 2 || !parse_pos_ll(tokens[1], eid)) {
            out.push_back("ERR BAD_ARG");
            return false;
        }
        cmd_delete_expense(store, eid, out);
        return false;
    }
    if (cmd == "UNDO") {
        if (tokens.size() != 1) {
            out.push_back("ERR BAD_ARG");
            return false;
        }
        history_revert_last(store, out);
        return false;
    }
    if (cmd == "RANGE") {
        ll lo = 0;
        ll hi = 0;
        if (tokens.size() != 3 || !parse_range_bounds(tokens[1], tokens[2], lo, hi)) {
            out.push_back("ERR BAD_ARG");
            return false;
        }
        cmd_query_range(store, lo, hi, out);
        return false;
    }
    if (cmd == "STATS") {
        if (tokens.size() != 1) {
            out.push_back("ERR BAD_ARG");
            return false;
        }
        cmd_stats(store, out);
        return false;
    }
    if (cmd == "SUMMARY") {
        if (tokens.size() != 1) {
            out.push_back("ERR BAD_ARG");
            return false;
        }
        cmd_summary(store, out);
        return false;
    }
    if (cmd == "TOP") {
        ll k = 0;
        if (tokens.size() != 2 || !parse_pos_ll(tokens[1], k)) {
            out.push_back("ERR BAD_ARG");
            return false;
        }
        cmd_top_categories(store, k, out);
        return false;
    }
    if (cmd == "LIST") {
        if (tokens.size() != 2) {
            out.push_back("ERR BAD_ARG");
            return false;
        }
        cmd_list_category(store, tokens[1], out);
        return false;
    }
    out.push_back("ERR INVALID_CMD");
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    LedgerStore store;
    store_init(store);
    string line;
    vector<string> out_lines;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize_line(line);
        if (tokens.empty()) {
            continue;
        }
        if (dispatch_command(store, tokens, out_lines)) {
            break;
        }
    }
    for (size_t i = 0; i < out_lines.size(); i++) {
        cout << out_lines[i] << '\n';
    }
    return 0;
}

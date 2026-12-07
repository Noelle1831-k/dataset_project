#include "app.hpp"

using namespace std;

static vector<string> cmd_undo(const vector<string> &tokens, Store &store, History &hist) {
    vector<string> out;
    if (!arg_count(tokens, 0)) {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    string label;
    string key;
    if (!undo_action(hist, store, label, key)) {
        out.push_back("ERR EMPTY_HISTORY");
        return out;
    }
    out.push_back("UNDO " + label + " " + key);
    return out;
}

static vector<string> cmd_stats(const vector<string> &tokens, Store &store, History &hist) {
    vector<string> out;
    if (!arg_count(tokens, 0)) {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    out.push_back(stats_report(store));
    (void)hist;
    return out;
}

static vector<string> cmd_history(const vector<string> &tokens, Store &store, History &hist) {
    vector<string> out;
    if (!arg_count(tokens, 1)) {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    long long limit = 0;
    if (!parse_nonneg(tokens[1], limit)) {
        out.push_back("ERR BAD_INT");
        return out;
    }
    vector<Action> rows = recent_actions(hist, limit);
    out.push_back("HISTORY " + to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); i += 1) {
        out.push_back("H " + to_string(rows[i].seq) + " " + label_for(rows[i].kind) + " " + rows[i].key);
    }
    (void)store;
    return out;
}

static string upper_of(const string &text) {
    string out = text;
    for (size_t i = 0; i < out.size(); i += 1) {
        char ch = out[i];
        if (ch >= 'a' && ch <= 'z') {
            out[i] = static_cast<char>(ch - 32);
        }
    }
    return out;
}

static vector<string> dispatch(const vector<string> &tokens, Store &store, History &hist) {
    string name = upper_of(tokens[0]);
    if (name == "TEAM") {
        return cmd_team(tokens, store, hist);
    }
    if (name == "FIXTURE") {
        return cmd_fixture(tokens, store, hist);
    }
    if (name == "PREDICT") {
        return cmd_predict(tokens, store, hist);
    }
    if (name == "EVAL") {
        return cmd_eval(tokens, store, hist);
    }
    if (name == "UNDO") {
        return cmd_undo(tokens, store, hist);
    }
    if (name == "QUERY") {
        return cmd_query(tokens, store, hist);
    }
    if (name == "RANK") {
        return cmd_rank(tokens, store, hist);
    }
    if (name == "STATS") {
        return cmd_stats(tokens, store, hist);
    }
    if (name == "HISTORY") {
        return cmd_history(tokens, store, hist);
    }
    vector<string> out;
    out.push_back("ERR UNKNOWN_CMD");
    return out;
}

int main(void) {
    Store store;
    History hist;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string name = upper_of(tokens[0]);
        if (name == "QUIT" || name == "END" || name == "EXIT") {
            break;
        }
        vector<string> out = dispatch(tokens, store, hist);
        for (size_t i = 0; i < out.size(); i += 1) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}

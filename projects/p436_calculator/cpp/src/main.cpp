#include "app.hpp"

using namespace std;

vector<string> handle_hist(History &hist, const vector<string> &args) {
    vector<string> out;
    if (args.size() > 1) {
        out.push_back("ERR ARG HIST");
        return out;
    }
    int limit = hist.size();
    if (args.size() == 1) {
        long long bound = 0;
        if (!parse_bound(args[0], 0, 100000, bound)) {
            out.push_back("ERR BADARG " + args[0]);
            return out;
        }
        limit = (int)bound;
    }
    vector<Entry> entries = history_window(hist, limit);
    out.push_back("OK HIST " + to_string(entries.size()));
    vector<string> details = describe(entries);
    for (int i = 0; i < (int)details.size(); i += 1) {
        out.push_back(details[i]);
    }
    return out;
}

vector<string> handle_stats(Store &store, const vector<string> &args) {
    vector<string> out;
    if (args.size() > 1) {
        out.push_back("ERR ARG STATS");
        return out;
    }
    long long top = -1;
    if (args.size() == 1) {
        long long bound = 0;
        if (!parse_bound(args[0], 0, 100, bound)) {
            out.push_back("ERR BADARG " + args[0]);
            return out;
        }
        top = bound;
    }
    Stats stats = summary(store);
    out.push_back(format_stats(stats));
    if (top >= 0) {
        vector<pair<string, long long> > items = store.items();
        vector<string> rows = rank_lines(items, (int)top);
        for (int i = 0; i < (int)rows.size(); i += 1) {
            out.push_back(rows[i]);
        }
    }
    return out;
}

vector<string> dispatch(const vector<string> &tokens, Store &store, History &hist) {
    vector<string> out;
    string cmd = tokens[0];
    for (size_t i = 0; i < cmd.size(); i += 1) {
        cmd[i] = (char)toupper((unsigned char)cmd[i]);
    }
    vector<string> args;
    for (size_t i = 1; i < tokens.size(); i += 1) {
        args.push_back(tokens[i]);
    }
    if (cmd == "SET") {
        return cmd_set(store, hist, args);
    }
    if (cmd == "DEL") {
        return cmd_del(store, hist, args);
    }
    if (cmd == "CALC") {
        return cmd_calc(store, hist, args);
    }
    if (cmd == "CONV") {
        return cmd_conv(store, hist, args);
    }
    if (cmd == "HIST") {
        return handle_hist(hist, args);
    }
    if (cmd == "UNDO") {
        if (!args.empty()) {
            out.push_back("ERR ARG UNDO");
            return out;
        }
        string kind = "";
        string name = "";
        if (!hist.undo(store, kind, name)) {
            out.push_back("ERR EMPTY");
            return out;
        }
        out.push_back("OK UNDO " + kind + " " + name);
        return out;
    }
    if (cmd == "STATS") {
        return handle_stats(store, args);
    }
    out.push_back("ERR CMD " + tokens[0]);
    return out;
}

int main(void) {
    Store store;
    History hist;
    vector<string> output;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (is_comment(tokens)) {
            continue;
        }
        string cmd = tokens[0];
        for (size_t i = 0; i < cmd.size(); i += 1) {
            cmd[i] = (char)toupper((unsigned char)cmd[i]);
        }
        if (cmd == "EOF" || cmd == "QUIT") {
            break;
        }
        vector<string> lines = dispatch(tokens, store, hist);
        for (size_t i = 0; i < lines.size(); i += 1) {
            output.push_back(lines[i]);
        }
    }
    for (size_t i = 0; i < output.size(); i += 1) {
        cout << output[i] << "\n";
    }
    return 0;
}

#include "app.hpp"
#include <iostream>

using namespace std;

static bool dispatch(Store &st, History &h, const vector<string> &toks,
                     vector<string> &out) {
    const string &verb = toks[0];
    if (verb == "QUIT") {
        return false;
    }
    if (is_mutator(verb)) {
        Store before = clone_store(st);
        string msg = apply_mutation(st, toks);
        if (msg.compare(0, 3, "OK ") == 0) {
            history_push(h, before);
        }
        out.push_back(msg);
        return true;
    }
    if (verb == "PATH") {
        if (toks.size() != 3) {
            out.push_back("ERR BAD_ARGS");
            return true;
        }
        const string &a = toks[1];
        const string &b = toks[2];
        if (!ident_ok(a) || !ident_ok(b)) {
            out.push_back("ERR BAD_ARGS");
            return true;
        }
        if (!has_module(st, a)) {
            out.push_back("ERR NO_SUCH " + a);
            return true;
        }
        if (!has_module(st, b)) {
            out.push_back("ERR NO_SUCH " + b);
            return true;
        }
        vector<string> path;
        if (!bfs_path(st, a, b, path)) {
            out.push_back("PATH -1");
            return true;
        }
        string text = "PATH " + to_string(path.size() - 1) + " ";
        for (size_t i = 0; i < path.size(); i += 1) {
            if (i > 0) {
                text += " > ";
            }
            text += path[i];
        }
        out.push_back(text);
        return true;
    }
    if (verb == "IMPACT") {
        if (toks.size() != 2) {
            out.push_back("ERR BAD_ARGS");
            return true;
        }
        const string &mid = toks[1];
        if (!ident_ok(mid)) {
            out.push_back("ERR BAD_ARGS");
            return true;
        }
        if (!has_module(st, mid)) {
            out.push_back("ERR NO_SUCH " + mid);
            return true;
        }
        out.push_back(impact_line(st, mid));
        return true;
    }
    if (verb == "TOP") {
        if (toks.size() != 2) {
            out.push_back("ERR BAD_ARGS");
            return true;
        }
        long long k = 0;
        if (!parse_int(toks[1], 0, 1000000, k)) {
            out.push_back("ERR BAD_ARGS");
            return true;
        }
        out = format_top(top_rows(st, k));
        return true;
    }
    if (verb == "LIST") {
        if (toks.size() != 2) {
            out.push_back("ERR BAD_ARGS");
            return true;
        }
        if (!is_filter(toks[1])) {
            out.push_back("ERR BAD_KIND");
            return true;
        }
        out = list_lines(st, toks[1]);
        return true;
    }
    if (verb == "STATS") {
        if (toks.size() != 1) {
            out.push_back("ERR BAD_ARGS");
            return true;
        }
        out.push_back(stats_line(st));
        return true;
    }
    if (verb == "UNDO") {
        if (toks.size() != 1) {
            out.push_back("ERR BAD_ARGS");
            return true;
        }
        if (!history_undo(h, st)) {
            out.push_back("ERR NO_UNDO");
            return true;
        }
        out.push_back("OK UNDO");
        return true;
    }
    out.push_back("ERR BAD_VERB");
    return true;
}

int main(void) {
    Store st;
    History hist;
    string line;
    while (getline(cin, line)) {
        vector<string> toks = tokenize(line);
        if (toks.empty()) {
            continue;
        }
        vector<string> out;
        if (!dispatch(st, hist, toks, out)) {
            break;
        }
        for (size_t i = 0; i < out.size(); i += 1) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}

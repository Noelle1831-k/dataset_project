#include "app.hpp"

#include <iostream>

using namespace std;

static vector<string> err_lines(const string &code) {
    vector<string> lines;
    lines.push_back("ERR " + code);
    return lines;
}

static vector<string> ok_lines(const string &verb, const string &tid, const Store &store) {
    vector<string> lines;
    lines.push_back("OK " + verb + " " + tid);
    lines.push_back("COUNT " + to_string(store.trips.size()));
    return lines;
}

static vector<string> dispatch(Store &store, const string &verb, const vector<string> &args) {
    if (verb == "ADD") {
        if (args.size() != 7 && args.size() != 8) {
            return err_lines("SYNTAX");
        }
        string err = mut_add(store, args);
        if (!err.empty()) {
            return err_lines(err);
        }
        return ok_lines("ADD", args[0], store);
    }
    if (verb == "UPD") {
        if (args.size() != 3) {
            return err_lines("SYNTAX");
        }
        string err = mut_upd(store, args);
        if (!err.empty()) {
            return err_lines(err);
        }
        return ok_lines("UPD", args[0], store);
    }
    if (verb == "DEL") {
        if (args.size() != 1) {
            return err_lines("SYNTAX");
        }
        string err = mut_del(store, args);
        if (!err.empty()) {
            return err_lines(err);
        }
        return ok_lines("DEL", args[0], store);
    }
    if (verb == "UNDO") {
        if (args.size() > 1) {
            return err_lines("SYNTAX");
        }
        long long steps = 1;
        if (args.size() == 1 && !parse_int(args[0], steps)) {
            return err_lines("UNDO");
        }
        if (steps < 1 || steps > MAX_TRIPS) {
            return err_lines("UNDO");
        }
        string err = hist_undo(store, static_cast<int>(steps));
        if (!err.empty()) {
            return err_lines(err);
        }
        vector<string> lines;
        lines.push_back("OK UNDO " + to_string(steps));
        lines.push_back("COUNT " + to_string(store.trips.size()));
        return lines;
    }
    if (verb == "LIST") {
        if (args.size() != 1) {
            return err_lines("SYNTAX");
        }
        string mode;
        if (!normalize_mode(args[0], mode)) {
            return err_lines("MODE");
        }
        return render_list(store, mode);
    }
    if (verb == "TOP") {
        if (args.size() != 1) {
            return err_lines("SYNTAX");
        }
        long long k = 0;
        if (!parse_int(args[0], k) || k < 1 || k > MAX_TRIPS) {
            return err_lines("K");
        }
        return render_top(store, static_cast<int>(k));
    }
    if (verb == "STATS") {
        if (args.size() != 0) {
            return err_lines("SYNTAX");
        }
        return build_stats(store);
    }
    return err_lines("SYNTAX");
}

int main(void) {
    Store store;
    store_init(store);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        vector<string> args(tokens.begin() + 1, tokens.end());
        vector<string> out = dispatch(store, tokens[0], args);
        for (size_t i = 0; i < out.size(); i += 1) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}

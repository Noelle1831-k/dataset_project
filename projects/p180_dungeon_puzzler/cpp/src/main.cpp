#include "app.hpp"

static vector<string> dispatch(Store &store, History &hist, const vector<string> &tok) {
    string head = tok[0];
    for (size_t i = 0; i < head.size(); i += 1) {
        if (head[i] >= 'a' && head[i] <= 'z') {
            head[i] = head[i] - 32;
        }
    }
    if (head == "INIT") {
        return do_init(store, hist, tok);
    }
    if (head == "ADD") {
        return do_add(store, hist, tok);
    }
    if (head == "HINT") {
        return do_hint(store, hist, tok);
    }
    if (head == "SOLVE") {
        return do_solve(store, hist, tok);
    }
    if (head == "MOVE") {
        return do_move(store, hist, tok);
    }
    if (head == "QUERY") {
        return do_query(store, tok);
    }
    if (head == "RANK") {
        return do_rank(store, tok);
    }
    if (head == "UNDO") {
        if (!store.ready) {
            return vector<string>(1, "ERR INIT");
        }
        if (!arity(tok, 1)) {
            return vector<string>(1, "ERR ARG");
        }
        return undo_command(store, hist);
    }
    if (head == "STATS") {
        if (!store.ready) {
            return vector<string>(1, "ERR INIT");
        }
        return do_stats(store);
    }
    if (head == "STATE") {
        if (!store.ready) {
            return vector<string>(1, "ERR INIT");
        }
        return do_state(store, hist);
    }
    return vector<string>(1, "ERR CMD");
}

int main(void) {
    Store store;
    History hist;
    string line;
    while (getline(cin, line)) {
        vector<string> tok = tokens(line);
        if (tok.empty()) {
            continue;
        }
        if (!tok[0].empty() && tok[0][0] == '#') {
            continue;
        }
        string head = tok[0];
        for (size_t i = 0; i < head.size(); i += 1) {
            if (head[i] >= 'a' && head[i] <= 'z') {
                head[i] = head[i] - 32;
            }
        }
        if (head == "QUIT") {
            break;
        }
        vector<string> out = dispatch(store, hist, tok);
        for (size_t i = 0; i < out.size(); i += 1) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}

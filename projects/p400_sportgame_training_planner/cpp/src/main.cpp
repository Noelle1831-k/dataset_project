#include "app.hpp"
#include <iostream>

static string to_upper(const string &src) {
    string dst = src;
    for (size_t index = 0; index < dst.size(); index += 1) {
        if (dst[index] >= 'a' && dst[index] <= 'z') {
            dst[index] = (char)(dst[index] - 32);
        }
    }
    return dst;
}

static bool is_stateful(const string &cmd) {
    static const char *names[] = {"ADD", "UPDATE", "DEL", "UNDO", "LIST", "TOP", "STATS", "STATE"};
    for (int index = 0; index < 8; index += 1) {
        if (cmd == names[index]) {
            return true;
        }
    }
    return false;
}

vector<string> dispatch(Store &store, History &history, const vector<string> &tokens) {
    vector<string> out;
    string cmd = to_upper(tokens[0]);
    if (!is_stateful(cmd) && cmd != "INIT") {
        out.push_back(ERR_SYNTAX);
        return out;
    }
    if (cmd == "INIT") {
        if (!arity(tokens, 4)) {
            out.push_back(ERR_SYNTAX);
            return out;
        }
        string athlete;
        string sport;
        int capacity = 0;
        bool ok = parse_name(tokens[1], MAX_ITEM_NAME, athlete);
        ok = parse_name(tokens[2], MAX_ITEM_NAME, sport) && ok;
        ok = parse_bounded(tokens[3], MIN_CAPACITY, MAX_CAPACITY, capacity) && ok;
        if (!ok) {
            out.push_back(ERR_ARG);
            return out;
        }
        store.reset(athlete, sport, capacity);
        history.clear();
        out.push_back("OK INIT");
        return out;
    }
    if (cmd == "STATS" || cmd == "STATE" || cmd == "UNDO") {
        if (!arity(tokens, 1)) {
            out.push_back(ERR_SYNTAX);
            return out;
        }
        if (!store.ready) {
            out.push_back(ERR_NOINIT);
            return out;
        }
        if (cmd == "STATE") {
            out.push_back(render_state(store));
        } else if (cmd == "STATS") {
            out.push_back(render_stats(store));
        } else {
            out.push_back(history.undo(store));
        }
        return out;
    }
    if (cmd == "LIST") {
        if (tokens.size() < 1 || tokens.size() > 2) {
            out.push_back(ERR_SYNTAX);
            return out;
        }
        if (!store.ready) {
            out.push_back(ERR_NOINIT);
            return out;
        }
        int min_cost = 0;
        if (tokens.size() == 2) {
            if (!parse_bounded(tokens[1], 0, MAX_CAPACITY, min_cost)) {
                out.push_back(ERR_ARG);
                return out;
            }
        }
        return render_list(store, min_cost);
    }
    if (cmd == "TOP") {
        if (!arity(tokens, 2)) {
            out.push_back(ERR_SYNTAX);
            return out;
        }
        if (!store.ready) {
            out.push_back(ERR_NOINIT);
            return out;
        }
        int limit = 0;
        if (!parse_bounded(tokens[1], 1, 1000, limit)) {
            out.push_back(ERR_ARG);
            return out;
        }
        return render_top(store, limit);
    }
    if (cmd == "DEL") {
        if (!arity(tokens, 2)) {
            out.push_back(ERR_SYNTAX);
            return out;
        }
        if (!store.ready) {
            out.push_back(ERR_NOINIT);
            return out;
        }
        int item_id = 0;
        if (!parse_id(tokens[1], item_id)) {
            out.push_back(ERR_ARG);
            return out;
        }
        out.push_back(delete_item(store, history, item_id));
        return out;
    }
    if (!arity(tokens, 5)) {
        out.push_back(ERR_SYNTAX);
        return out;
    }
    if (!store.ready) {
        out.push_back(ERR_NOINIT);
        return out;
    }
    int item_id = 0;
    string name;
    if (cmd == "ADD") {
        if (!parse_name(tokens[1], MAX_ITEM_NAME, name)) {
            out.push_back(ERR_ARG);
            return out;
        }
    } else if (!parse_id(tokens[1], item_id)) {
        out.push_back(ERR_ARG);
        return out;
    }
    int sets = 0;
    int reps = 0;
    int load = 0;
    bool ok = parse_bounded(tokens[2], 1, 20, sets);
    ok = parse_bounded(tokens[3], 1, 100, reps) && ok;
    ok = parse_bounded(tokens[4], 0, 500, load) && ok;
    if (!ok) {
        out.push_back(ERR_ARG);
        return out;
    }
    if (cmd == "ADD") {
        out.push_back(add_item(store, history, name, sets, reps, load));
    } else {
        out.push_back(update_item(store, history, item_id, sets, reps, load));
    }
    return out;
}

int main(void) {
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (to_upper(tokens[0]) == "QUIT") {
            break;
        }
        vector<string> lines = dispatch(store, history, tokens);
        for (size_t index = 0; index < lines.size(); index += 1) {
            cout << lines[index] << "\n";
        }
    }
    return 0;
}

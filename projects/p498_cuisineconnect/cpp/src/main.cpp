// stdin -> stdout command router for the CuisineConnect engine.

#include "app.hpp"

#include <iostream>

using namespace std;

static vector<string> handle_create(Store &store, History &history, const vector<string> &tokens) {
    vector<string> out;
    if (tokens[0] == "RESTAURANT") {
        parse_arity(tokens, 5);
        int rid = parse_bounded(tokens[1], 1, 9999);
        string name = parse_name(tokens[2]);
        int capacity = parse_bounded(tokens[3], 1, 200);
        int prep = parse_bounded(tokens[4], 0, 600);
        add_restaurant(store, history, rid, name, capacity, prep);
        out.push_back("OK RESTAURANT " + to_string(rid));
        return out;
    }
    parse_arity(tokens, 7);
    int did = parse_bounded(tokens[1], 1, 99999);
    int rid = parse_bounded(tokens[2], 1, 9999);
    string name = parse_name(tokens[3]);
    int price = parse_bounded(tokens[4], 1, 100000);
    int prep = parse_bounded(tokens[5], 1, 240);
    if (!valid_diet(tokens[6])) {
        throw CommandError{"ARG"};
    }
    add_dish(store, history, did, rid, name, price, prep, tokens[6]);
    out.push_back("OK DISH " + to_string(did));
    return out;
}

static vector<string> handle_order(Store &store, History &history, const vector<string> &tokens) {
    vector<string> out;
    if (tokens.size() < 7) {
        throw CommandError{"SYNTAX"};
    }
    int oid = parse_bounded(tokens[1], 1, 999999);
    int rid = parse_bounded(tokens[2], 1, 9999);
    int slot = parse_slot(tokens[3]);
    if (!valid_mode(tokens[4])) {
        throw CommandError{"ARG"};
    }
    int count = parse_bounded(tokens[5], 1, 5);
    vector<pair<int, int> > pairs;
    for (size_t i = 6; i < tokens.size(); i += 1) {
        pairs.push_back(parse_pair(tokens[i]));
    }
    if (count != static_cast<int>(pairs.size())) {
        throw CommandError{"SYNTAX"};
    }
    add_order(store, history, oid, rid, slot, tokens[4], pairs);
    out.push_back("OK ORDER " + to_string(oid));
    return out;
}

static vector<string> handle_mutation(Store &store, History &history, const vector<string> &tokens) {
    vector<string> out;
    if (tokens[0] == "CUSTOM") {
        parse_arity(tokens, 3);
        int oid = parse_bounded(tokens[1], 1, 999999);
        if (custom_index(tokens[2]) < 0) {
            throw CommandError{"ARG"};
        }
        apply_custom(store, history, oid, tokens[2]);
        out.push_back("OK CUSTOM " + to_string(oid) + " " + tokens[2]);
        return out;
    }
    if (tokens[0] == "SCHEDULE") {
        parse_arity(tokens, 3);
        int oid = parse_bounded(tokens[1], 1, 999999);
        int slot = parse_slot(tokens[2]);
        schedule(store, history, oid, slot);
        out.push_back("OK SCHEDULE " + to_string(oid) + " " + to_string(slot));
        return out;
    }
    if (tokens[0] == "DEL") {
        parse_arity(tokens, 2);
        int oid = parse_bounded(tokens[1], 1, 999999);
        cancel(store, history, oid);
        out.push_back("OK DEL " + to_string(oid));
        return out;
    }
    parse_arity(tokens, 1);
    pair<string, int> undone = history_undo(history, store);
    out.push_back("OK UNDO " + undone.first + " " + to_string(undone.second));
    return out;
}

static vector<string> handle_query(Store &store, const vector<string> &tokens) {
    if (tokens[0] == "MENU") {
        parse_arity(tokens, 2);
        return menu_report(store, parse_bounded(tokens[1], 1, 9999));
    }
    if (tokens[0] == "ORDERS") {
        parse_arity(tokens, 3);
        int rid = parse_bounded(tokens[1], 1, 9999);
        return orders_report(store, rid, parse_status_filter(tokens[2]));
    }
    if (tokens[0] == "RANK") {
        parse_arity(tokens, 3);
        int rid = parse_bounded(tokens[1], 1, 9999);
        return rank_report(store, rid, parse_bounded(tokens[2], 1, 500));
    }
    if (tokens.size() > 2) {
        throw CommandError{"SYNTAX"};
    }
    int rid = 0;
    bool scoped = tokens.size() == 2;
    if (scoped) {
        rid = parse_bounded(tokens[1], 1, 9999);
    }
    return stats_report(store, rid, scoped);
}

static vector<string> dispatch(Store &store, History &history, const vector<string> &tokens) {
    string verb = tokens[0];
    if (verb == "RESTAURANT" || verb == "DISH") {
        return handle_create(store, history, tokens);
    }
    if (verb == "ORDER") {
        return handle_order(store, history, tokens);
    }
    if (verb == "CUSTOM" || verb == "SCHEDULE" || verb == "DEL" || verb == "UNDO") {
        return handle_mutation(store, history, tokens);
    }
    if (verb == "MENU" || verb == "ORDERS" || verb == "RANK" || verb == "STATS") {
        return handle_query(store, tokens);
    }
    throw CommandError{"UNKNOWN"};
}

int run_engine() {
    Store store;
    History history;
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            return 0;
        }
        try {
            vector<string> lines = dispatch(store, history, tokens);
            for (size_t i = 0; i < lines.size(); i += 1) {
                cout << lines[i] << "\n";
            }
        } catch (const CommandError &err) {
            cout << "ERR " << err.code << "\n";
        }
    }
    return 0;
}

int main(void) {
    return run_engine();
}

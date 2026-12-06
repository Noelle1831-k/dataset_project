#include "app.hpp"

#include <string>
#include <vector>

using namespace std;

string add_component(App &state, const vector<string> &tokens) {
    if (tokens.size() != 7) {
        return "ERR SYNTAX";
    }
    long long id = 0;
    if (!parse_int(tokens[1], id)) {
        return "ERR SYNTAX";
    }
    if (id < 1 || id > 1000000) {
        return "ERR VALUE";
    }
    int parent = 0;
    if (tokens[2] != "-") {
        long long raw_parent = 0;
        if (!parse_int(tokens[2], raw_parent)) {
            return "ERR SYNTAX";
        }
        if (raw_parent < 1 || raw_parent > 1000000) {
            return "ERR VALUE";
        }
        parent = static_cast<int>(raw_parent);
    }
    if (!valid_name(tokens[3])) {
        return "ERR SYNTAX";
    }
    int loc = 0;
    int cc = 0;
    int dup = 0;
    int parsed = parse_metrics(tokens, 4, loc, cc, dup);
    if (parsed == 0) {
        return "ERR SYNTAX";
    }
    if (parsed < 0) {
        return "ERR VALUE";
    }
    if (get_item(state, static_cast<int>(id)) != nullptr) {
        return "ERR DUP_ID";
    }
    if (parent != 0 && get_item(state, parent) == nullptr) {
        return "ERR PARENT";
    }
    record(state, "ADD", snapshot(state));
    Item item{static_cast<int>(id), parent, tokens[3], loc, cc, dup};
    state.items[item.id] = item;
    long long score = score_of(state, state.items[item.id]);
    return "OK ADD " + to_string(id) + " " + to_string(score);
}

string update_component(App &state, const vector<string> &tokens) {
    if (tokens.size() != 5) {
        return "ERR SYNTAX";
    }
    long long id = 0;
    if (!parse_int(tokens[1], id)) {
        return "ERR SYNTAX";
    }
    if (id < 1 || id > 1000000) {
        return "ERR VALUE";
    }
    int loc = 0;
    int cc = 0;
    int dup = 0;
    int parsed = parse_metrics(tokens, 2, loc, cc, dup);
    if (parsed == 0) {
        return "ERR SYNTAX";
    }
    if (parsed < 0) {
        return "ERR VALUE";
    }
    Item *item = get_item(state, static_cast<int>(id));
    if (item == nullptr) {
        return "ERR NOT_FOUND";
    }
    record(state, "UPDATE", snapshot(state));
    item->loc = loc;
    item->cc = cc;
    item->dup = dup;
    long long score = score_of(state, *item);
    return "OK UPDATE " + to_string(id) + " " + to_string(score);
}

string delete_component(App &state, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    long long id = 0;
    if (!parse_int(tokens[1], id)) {
        return "ERR SYNTAX";
    }
    if (id < 1 || id > 1000000) {
        return "ERR VALUE";
    }
    if (get_item(state, static_cast<int>(id)) == nullptr) {
        return "ERR NOT_FOUND";
    }
    if (has_children(state, static_cast<int>(id))) {
        return "ERR CHILDREN";
    }
    record(state, "DELETE", snapshot(state));
    delete_item(state, static_cast<int>(id));
    return "OK DELETE " + to_string(id);
}

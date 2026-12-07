#include "app.hpp"

#include <string>

using namespace std;

string cmd_add(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 5) {
        return "ERR ARG";
    }
    ll modules = 0;
    ll loc = 0;
    ll complexity = 0;
    ll team = 0;
    if (!parse_nonneg(args[1], modules) || !parse_nonneg(args[2], loc) ||
        !parse_positive(args[3], complexity) || !parse_positive(args[4], team)) {
        return "ERR ARG";
    }
    if (!valid_id(args[0])) {
        return "ERR ARG";
    }
    if (!in_range(modules, 0, 10000) || !in_range(loc, 0, 100000000) ||
        !in_range(complexity, 1, 100) || !in_range(team, 1, 256)) {
        return "ERR ARG";
    }
    Item *item = add_item(store, args[0], modules, loc, complexity, team);
    if (item == NULL) {
        return "ERR EXISTS";
    }
    record_action(history, "ADD", args[0], -1, 0, NULL);
    return "OK ADD " + args[0];
}

string cmd_set(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 3) {
        return "ERR ARG";
    }
    int index = field_index(args[1]);
    ll value = 0;
    if (!valid_id(args[0]) || index < 0 || !parse_nonneg(args[2], value)) {
        return "ERR ARG";
    }
    if (!valid_field_value(index, value)) {
        return "ERR ARG";
    }
    Item *item = find_item(store, args[0]);
    if (item == NULL) {
        return "ERR NOT_FOUND";
    }
    ll old_value = field_value(*item, index);
    set_field(*item, index, value);
    record_action(history, "SET", args[0], index, old_value, NULL);
    return "OK SET " + args[0];
}

string cmd_del(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    if (!valid_id(args[0])) {
        return "ERR ARG";
    }
    Item *item = find_item(store, args[0]);
    if (item == NULL) {
        return "ERR NOT_FOUND";
    }
    Item snapshot = *item;
    if (!remove_item(store, args[0])) {
        return "ERR NOT_FOUND";
    }
    record_action(history, "DEL", args[0], -1, 0, &snapshot);
    return "OK DEL " + args[0];
}

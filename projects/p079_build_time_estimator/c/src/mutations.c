#include "app.h"

void cmd_add(Store *store, History *history, char *args[], int nargs, char *out, int cap) {
    ll modules = 0;
    ll loc = 0;
    ll complexity = 0;
    ll team = 0;
    if (nargs != 5) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (!parse_nonneg(args[1], &modules) || !parse_nonneg(args[2], &loc) ||
        !parse_positive(args[3], &complexity) || !parse_positive(args[4], &team)) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (!valid_id(args[0]) || !in_range(modules, 0, 10000) ||
        !in_range(loc, 0, 100000000) || !in_range(complexity, 1, 100) ||
        !in_range(team, 1, 256)) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (find_item(store, args[0]) != NULL) {
        snprintf(out, (size_t)cap, "ERR EXISTS");
        return;
    }
    if (add_item(store, args[0], modules, loc, complexity, team) == NULL) {
        snprintf(out, (size_t)cap, "ERR FULL");
        return;
    }
    record_action(history, ACTION_ADD, args[0], -1, 0, NULL);
    snprintf(out, (size_t)cap, "OK ADD %s", args[0]);
}

void cmd_set(Store *store, History *history, char *args[], int nargs, char *out, int cap) {
    if (nargs != 3) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    ll value = 0;
    int index = field_index(args[1]);
    if (!valid_id(args[0]) || index < 0 || !parse_nonneg(args[2], &value)) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (!valid_field_value(index, value)) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    Item *item = find_item(store, args[0]);
    if (item == NULL) {
        snprintf(out, (size_t)cap, "ERR NOT_FOUND");
        return;
    }
    ll old_value = field_value(item, index);
    set_field(item, index, value);
    record_action(history, ACTION_SET, args[0], index, old_value, NULL);
    snprintf(out, (size_t)cap, "OK SET %s", args[0]);
}

void cmd_del(Store *store, History *history, char *args[], int nargs, char *out, int cap) {
    if (nargs != 1 || !valid_id(args[0])) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    Item *item = find_item(store, args[0]);
    if (item == NULL) {
        snprintf(out, (size_t)cap, "ERR NOT_FOUND");
        return;
    }
    Item snapshot = *item;
    if (!remove_item(store, args[0])) {
        snprintf(out, (size_t)cap, "ERR NOT_FOUND");
        return;
    }
    record_action(history, ACTION_DEL, args[0], -1, 0, &snapshot);
    snprintf(out, (size_t)cap, "OK DEL %s", args[0]);
}

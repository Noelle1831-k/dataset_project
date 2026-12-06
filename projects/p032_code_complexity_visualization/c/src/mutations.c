#include "app.h"

static char result[128];

static void fill_item(Item *item, int id, int parent, const char *name,
                      int loc, int cc, int dup) {
    item->id = id;
    item->parent = parent;
    strncpy(item->name, name, NAME_SIZE - 1);
    item->name[NAME_SIZE - 1] = '\0';
    item->loc = loc;
    item->cc = cc;
    item->dup = dup;
}

char *add_component(App *state, char tokens[][TOKEN_SIZE], int count) {
    if (count != 7) {
        return "ERR SYNTAX";
    }
    long long raw_id = 0;
    if (!parse_int(tokens[1], &raw_id)) {
        return "ERR SYNTAX";
    }
    if (raw_id < 1 || raw_id > 1000000) {
        return "ERR VALUE";
    }
    int parent = 0;
    if (strcmp(tokens[2], "-") != 0) {
        long long raw_parent = 0;
        if (!parse_int(tokens[2], &raw_parent)) {
            return "ERR SYNTAX";
        }
        if (raw_parent < 1 || raw_parent > 1000000) {
            return "ERR VALUE";
        }
        parent = (int)raw_parent;
    }
    if (!valid_name(tokens[3])) {
        return "ERR SYNTAX";
    }
    int loc = 0;
    int cc = 0;
    int dup = 0;
    int parsed = parse_metrics(tokens, 4, &loc, &cc, &dup);
    if (parsed == 0) {
        return "ERR SYNTAX";
    }
    if (parsed < 0) {
        return "ERR VALUE";
    }
    if (find_item(state, (int)raw_id) != NULL) {
        return "ERR DUP_ID";
    }
    if (parent != 0 && find_item(state, parent) == NULL) {
        return "ERR PARENT";
    }
    Item item;
    fill_item(&item, (int)raw_id, parent, tokens[3], loc, cc, dup);
    record_action(state, "ADD", &item);
    Item *stored = insert_item(state, &item);
    if (stored == NULL) {
        return "ERR STATE";
    }
    snprintf(result, sizeof(result), "OK ADD %d %lld", (int)raw_id,
             score_of(state, stored));
    return result;
}

char *update_component(App *state, char tokens[][TOKEN_SIZE], int count) {
    if (count != 5) {
        return "ERR SYNTAX";
    }
    long long raw_id = 0;
    if (!parse_int(tokens[1], &raw_id)) {
        return "ERR SYNTAX";
    }
    if (raw_id < 1 || raw_id > 1000000) {
        return "ERR VALUE";
    }
    int loc = 0;
    int cc = 0;
    int dup = 0;
    int parsed = parse_metrics(tokens, 2, &loc, &cc, &dup);
    if (parsed == 0) {
        return "ERR SYNTAX";
    }
    if (parsed < 0) {
        return "ERR VALUE";
    }
    Item *item = find_item(state, (int)raw_id);
    if (item == NULL) {
        return "ERR NOT_FOUND";
    }
    record_action(state, "UPDATE", item);
    item->loc = loc;
    item->cc = cc;
    item->dup = dup;
    snprintf(result, sizeof(result), "OK UPDATE %d %lld", (int)raw_id,
             score_of(state, item));
    return result;
}

char *delete_component(App *state, char tokens[][TOKEN_SIZE], int count) {
    if (count != 2) {
        return "ERR SYNTAX";
    }
    long long raw_id = 0;
    if (!parse_int(tokens[1], &raw_id)) {
        return "ERR SYNTAX";
    }
    if (raw_id < 1 || raw_id > 1000000) {
        return "ERR VALUE";
    }
    Item *item = find_item(state, (int)raw_id);
    if (item == NULL) {
        return "ERR NOT_FOUND";
    }
    if (has_children(state, (int)raw_id)) {
        return "ERR CHILDREN";
    }
    record_action(state, "DELETE", item);
    remove_item(state, (int)raw_id);
    snprintf(result, sizeof(result), "OK DELETE %d", (int)raw_id);
    return result;
}

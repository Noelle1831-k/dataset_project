#include "app.h"

static int child_before(App *state, const Item *left, const Item *right) {
    long long a = score_of(state, left);
    long long b = score_of(state, right);
    if (a != b) {
        return a > b;
    }
    return left->id < right->id;
}

void show_command(App *state, char tokens[][TOKEN_SIZE], int count) {
    if (count != 2) {
        puts("ERR SYNTAX");
        return;
    }
    long long raw_id = 0;
    if (!parse_int(tokens[1], &raw_id)) {
        puts("ERR SYNTAX");
        return;
    }
    if (raw_id < 1 || raw_id > 1000000) {
        puts("ERR VALUE");
        return;
    }
    Item *item = find_item(state, (int)raw_id);
    if (item == NULL) {
        puts("ERR NOT_FOUND");
        return;
    }
    const char *parent = item->parent == 0 ? "-" : "";
    if (item->parent == 0) {
        printf("ITEM %d %s %s %d %d %d %d %lld %s\n", item->id, parent,
               item->name, item->loc, item->cc, item->dup,
               depth_of(state, item->id), score_of(state, item), risk_of(state, item));
    } else {
        printf("ITEM %d %d %s %d %d %d %d %lld %s\n", item->id, item->parent,
               item->name, item->loc, item->cc, item->dup,
               depth_of(state, item->id), score_of(state, item), risk_of(state, item));
    }
    Item *children[MAX_ITEMS];
    int child_count = collect_children(state, item->id, children);
    for (int index = 1; index < child_count; index += 1) {
        Item *key = children[index];
        int cursor = index - 1;
        while (cursor >= 0 && child_before(state, key, children[cursor])) {
            children[cursor + 1] = children[cursor];
            cursor -= 1;
        }
        children[cursor + 1] = key;
    }
    for (int index = 0; index < child_count; index += 1) {
        printf("CHILD %d %s %lld\n", children[index]->id, children[index]->name,
               score_of(state, children[index]));
    }
    puts("END");
}

#include "app.h"

long long score_of(App *state, const Item *item) {
    int depth = depth_of(state, item->id);
    return (long long)item->loc + (long long)item->cc * 10 + (long long)depth * 25 +
           (long long)item->dup / 100;
}

const char *risk_of(App *state, const Item *item) {
    int depth = depth_of(state, item->id);
    if (item->cc >= 15 || depth >= 4 || item->dup >= 3000) {
        return "HIGH";
    }
    if (item->cc >= 8 || depth >= 3 || item->dup >= 1500) {
        return "MED";
    }
    return "LOW";
}

static int ranks_before(App *state, const Item *left, const Item *right) {
    long long a = score_of(state, left);
    long long b = score_of(state, right);
    if (a != b) {
        return a > b;
    }
    return left->id < right->id;
}

int rank_items(App *state, Item **out) {
    int count = state->count;
    for (int index = 0; index < count; index += 1) {
        out[index] = &state->items[index];
    }
    for (int index = 1; index < count; index += 1) {
        Item *key = out[index];
        int cursor = index - 1;
        while (cursor >= 0 && ranks_before(state, key, out[cursor])) {
            out[cursor + 1] = out[cursor];
            cursor -= 1;
        }
        out[cursor + 1] = key;
    }
    return count;
}

void top_command(App *state, char tokens[][TOKEN_SIZE], int count) {
    if (count != 2) {
        puts("ERR SYNTAX");
        return;
    }
    long long requested = 0;
    if (!parse_int(tokens[1], &requested)) {
        puts("ERR SYNTAX");
        return;
    }
    if (requested < 1 || requested > 1000000) {
        puts("ERR VALUE");
        return;
    }
    Item *items[MAX_ITEMS];
    int available = rank_items(state, items);
    int limit = available;
    if (requested < (long long)limit) {
        limit = (int)requested;
    }
    printf("TOP %d\n", limit);
    for (int index = 0; index < limit; index += 1) {
        printf("RANK %d %d %lld\n", index + 1, items[index]->id,
               score_of(state, items[index]));
    }
    puts("END");
}

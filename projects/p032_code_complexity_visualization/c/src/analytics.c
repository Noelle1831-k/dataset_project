#include "app.h"

const char *recommendation(App *state, const Item *item) {
    int depth = depth_of(state, item->id);
    if (depth >= 4) {
        return "DEEP";
    }
    if (item->cc >= 15) {
        return "BRANCH";
    }
    if (item->dup >= 3000) {
        return "DUPLICATE";
    }
    return "SCORE";
}

void stats_command(App *state, char tokens[][TOKEN_SIZE], int count) {
    (void)tokens;
    if (count != 1) {
        puts("ERR SYNTAX");
        return;
    }
    long long total_loc = 0;
    long long total_cc = 0;
    long long total_score = 0;
    long long total_dup = 0;
    int max_depth = 0;
    int high = 0;
    for (int index = 0; index < state->count; index += 1) {
        Item *item = &state->items[index];
        total_loc += item->loc;
        total_cc += item->cc;
        total_score += score_of(state, item);
        total_dup += item->dup;
        int depth = depth_of(state, item->id);
        if (depth > max_depth) {
            max_depth = depth;
        }
        if (strcmp(risk_of(state, item), "HIGH") == 0) {
            high += 1;
        }
    }
    long long average_score = state->count > 0 ? total_score / state->count : 0;
    long long average_dup = state->count > 0 ? total_dup / state->count : 0;
    printf("STATS %d %lld %lld %lld %d %d %lld\n", state->count, total_loc,
           total_cc, average_score, max_depth, high, average_dup);
    Item *items[MAX_ITEMS];
    int available = rank_items(state, items);
    int emitted = 0;
    for (int index = 0; index < available && emitted < 3; index += 1) {
        if (strcmp(risk_of(state, items[index]), "HIGH") != 0) {
            continue;
        }
        printf("REC %d %s\n", items[index]->id, recommendation(state, items[index]));
        emitted += 1;
    }
    puts("END");
}

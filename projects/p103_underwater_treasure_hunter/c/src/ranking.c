#include "app.h"

static bool comes_before(const Treasure *left, const Treasure *right) {
    if (left->value != right->value) {
        return left->value > right->value;
    }
    if (left->weight != right->weight) {
        return left->weight < right->weight;
    }
    return strcmp(left->id, right->id) < 0;
}

static int ordered_eligible(const State *state, int eligible[MAX_TREASURES]) {
    int count = 0;
    for (int index = 0; index < MAX_TREASURES; index += 1) {
        if (!state->revealed[index] || state->collected[index]) {
            continue;
        }
        int position = count;
        for (int scan = 0; scan < count; scan += 1) {
            if (comes_before(&TREASURES[index], &TREASURES[eligible[scan]])) {
                position = scan;
                break;
            }
        }
        for (int move = count; move > position; move -= 1) {
            eligible[move] = eligible[move - 1];
        }
        eligible[position] = index;
        count += 1;
    }
    return count;
}

void rank_command(State *state, int limit) {
    int eligible[MAX_TREASURES];
    int count = ordered_eligible(state, eligible);
    int shown = limit < count ? limit : count;
    printf("RANK %d\n", shown);
    for (int position = 0; position < shown; position += 1) {
        const Treasure *item = &TREASURES[eligible[position]];
        printf("%d %s %d %d %s\n", position + 1, item->id, item->value,
               item->weight, item->site);
    }
}

#include "app.h"

static int compare_rolls(const void *left_ptr, const void *right_ptr) {
    const Roll *left = (const Roll *)left_ptr;
    const Roll *right = (const Roll *)right_ptr;
    if (left->total != right->total) {
        return left->total > right->total ? -1 : 1;
    }
    if (left->id < right->id) {
        return -1;
    }
    if (left->id > right->id) {
        return 1;
    }
    return 0;
}

void cmd_rank(State *state, const TokenList *tokens) {
    long long values[TOKEN_COUNT];
    if (!parse_args(tokens, 1, values)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    long long limit = values[0];
    if (limit < 0) {
        printf("ERR BAD_RANGE\n");
        return;
    }
    Roll ordered[MAX_ROLLS];
    int index = 0;
    while (index < state->roll_count) {
        ordered[index] = state->rolls[index];
        index += 1;
    }
    qsort(ordered, (size_t)state->roll_count, sizeof(Roll), compare_rolls);
    int shown = state->roll_count;
    if (limit < shown) {
        shown = (int)limit;
    }
    int position = 1;
    index = 0;
    while (index < shown) {
        printf("RANK %d %d %lld\n", position, ordered[index].id, ordered[index].total);
        position += 1;
        index += 1;
    }
    printf("END %d\n", shown);
}

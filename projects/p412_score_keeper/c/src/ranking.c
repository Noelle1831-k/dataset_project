#include "app.h"

typedef struct {
    const char *name;
    int score;
    int events;
} Row;

static int compare_rows(const void *left_ptr, const void *right_ptr) {
    const Row *left = (const Row *)left_ptr;
    const Row *right = (const Row *)right_ptr;
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    if (left->events != right->events) {
        return left->events > right->events ? -1 : 1;
    }
    char left_name[NAME_CAP];
    char right_name[NAME_CAP];
    upper_copy(left_name, left->name, NAME_CAP);
    upper_copy(right_name, right->name, NAME_CAP);
    int folded = strcmp(left_name, right_name);
    if (folded != 0) {
        return folded;
    }
    return strcmp(left->name, right->name);
}

void handle_rank(State *state, const TokenList *args) {
    if (!state->active) {
        printf("ERR STATE\n");
        return;
    }
    if (args->count > 1) {
        printf("ERR RANK_ARGS\n");
        return;
    }
    int top_k = 2;
    if (args->count == 1) {
        if (!parse_bounded(args->items[0], 1, 64, &top_k)) {
            printf("ERR RANK_RANGE\n");
            return;
        }
    }
    Row rows[2];
    int index = 0;
    while (index < 2) {
        rows[index].name = team_name(state, index);
        rows[index].score = team_score(state, index);
        rows[index].events = team_events(state, index);
        index += 1;
    }
    qsort(rows, 2, sizeof(Row), compare_rows);
    if (top_k > 2) {
        top_k = 2;
    }
    printf("OK RANK n=%d\n", top_k);
    index = 0;
    while (index < top_k) {
        printf("ROW %d %s %d %d\n", index + 1, rows[index].name, rows[index].score, rows[index].events);
        index += 1;
    }
}

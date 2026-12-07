#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Shape *a = (const Shape *)left;
    const Shape *b = (const Shape *)right;
    long long area_a = shape_area(a);
    long long area_b = shape_area(b);
    if (area_a > area_b) {
        return -1;
    }
    if (area_a < area_b) {
        return 1;
    }
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

void ranking_top(State *state, char **args, int count) {
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long requested = 0;
    if (!parse_integer(args[0], &requested)) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (requested < 0) {
        printf("ERR DOMAIN\n");
        return;
    }
    Shape selected[MAX_SHAPES];
    for (size_t index = 0; index < state->count; index += 1) {
        selected[index] = state->shapes[index];
    }
    qsort(selected, state->count, sizeof(Shape), compare_rank);
    size_t limit = (size_t)requested;
    if (limit > state->count) {
        limit = state->count;
    }
    printf("COUNT %zu\n", limit);
    for (size_t index = 0; index < limit; index += 1) {
        printf("RANK %zu %lld %lld\n", index + 1, selected[index].id,
            shape_area(&selected[index]));
    }
}

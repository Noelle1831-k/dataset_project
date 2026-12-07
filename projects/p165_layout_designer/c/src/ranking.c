#include "app.h"

int rank_compare(const void *first, const void *second) {
    const Shape *a = (const Shape *)first;
    const Shape *b = (const Shape *)second;
    long long area_a = area_of(a);
    long long area_b = area_of(b);
    if (area_a != area_b) {
        return area_a > area_b ? -1 : 1;
    }
    if (a->layer != b->layer) {
        return a->layer < b->layer ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void apply_top(State *state, char tokens[][TOKEN_MAX], int count) {
    int k = 0;
    int status;
    int limit;
    int index;
    Shape ordered[MAX_SHAPES];
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    status = parse_int(tokens[1], 1, 4096, &k);
    if (status != OK_STATUS) {
        printf("%s\n", int_error(status));
        return;
    }
    for (index = 0; index < state->count; index += 1) {
        ordered[index] = state->shapes[index];
    }
    qsort(ordered, (size_t)state->count, sizeof(Shape), rank_compare);
    limit = (k < state->count) ? k : state->count;
    if (limit <= 0) {
        printf("TOP 0 -\n");
        return;
    }
    printf("TOP %d ", limit);
    for (index = 0; index < limit; index += 1) {
        if (index > 0) {
            printf(",");
        }
        printf("%s:%lld", ordered[index].id, area_of(&ordered[index]));
    }
    printf("\n");
}

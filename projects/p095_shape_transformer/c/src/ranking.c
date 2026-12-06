#include "app.h"

static int compare_rank(const void *left, const void *right) {
    Shape *a = *(Shape **)left;
    Shape *b = *(Shape **)right;
    if (a->area != b->area) {
        return a->area > b->area ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int ordered(State *state, const char *kind, Shape *rows[], int cap) {
    int n = 0;
    int i;
    for (i = 0; i < state->count && n < cap; i += 1) {
        if (kind == NULL || strcmp(state->shapes[i].kind, kind) == 0) {
            rows[n] = &state->shapes[i];
            n += 1;
        }
    }
    qsort(rows, (size_t)n, sizeof(Shape *), compare_rank);
    return n;
}

int cmd_rank(State *state, char toks[][MAX_TOKEN_LEN], int n) {
    long long limit;
    long long shown;
    long long i;
    const char *kind = NULL;
    Shape *rows[MAX_SHAPES];
    int count;
    if (n != 3 && n != 4) {
        printf("ERR SYNTAX\n");
        return 0;
    }
    if (!parse_integer(toks[2], &limit) || !in_range(limit, 1, 1000)) {
        printf("ERR ARG\n");
        return 0;
    }
    if (n == 4) {
        kind = toks[3];
        if (!valid_kind(kind)) {
            printf("ERR ARG\n");
            return 0;
        }
    }
    count = ordered(state, kind, rows, MAX_SHAPES);
    shown = limit;
    if (shown > count) {
        shown = count;
    }
    printf("OK RANK %lld\n", shown);
    for (i = 0; i < shown; i += 1) {
        Shape *shape = rows[i];
        printf("RANK %lld %s %lld\n", i + 1, shape->id, shape->area);
    }
    return 1;
}

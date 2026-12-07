#include "app.h"

static int compare_rows(const void *left, const void *right) {
    const Sku *a = *(const Sku *const *)left;
    const Sku *b = *(const Sku *const *)right;
    if (a->revenue != b->revenue) {
        return a->revenue > b->revenue ? -1 : 1;
    }
    return strcmp(a->name, b->name);
}

int collect_rows(const State *state, const Sku *rows[]) {
    int i;
    for (i = 0; i < state->sku_count; ++i) {
        rows[i] = &state->skus[i];
    }
    qsort(rows, (size_t)state->sku_count, sizeof(rows[0]), compare_rows);
    return state->sku_count;
}

void cmd_rank(State *state, const char tokens[][TOKEN_LEN], int count, char *out) {
    const Sku *rows[MAX_SKUS];
    long long k = 0;
    int total = 0;
    int limit = 0;
    int i;
    int offset = 0;
    if (count != 2) {
        strcpy(out, ERR_ARGS);
        return;
    }
    if (!int_arg(tokens, count, 1, &k)) {
        strcpy(out, ERR_ARGS);
        return;
    }
    if (k < 1) {
        strcpy(out, ERR_RANGE);
        return;
    }
    if (!state->ready) {
        strcpy(out, ERR_STATE);
        return;
    }
    total = collect_rows(state, rows);
    limit = k < (long long)total ? (int)k : total;
    offset = snprintf(out, OUT_SIZE, "RANK %d", limit);
    for (i = 0; i < limit; ++i) {
        offset += snprintf(out + offset, (size_t)(OUT_SIZE - offset), "\n%d %s %lld %lld",
                           i + 1, rows[i]->name, rows[i]->revenue, rows[i]->sold);
    }
}

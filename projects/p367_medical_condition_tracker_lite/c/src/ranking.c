#include "app.h"

int rank_before(const Condition *a, const Condition *b) {
    if (a->severity != b->severity) {
        return a->severity > b->severity;
    }
    if (a->duration != b->duration) {
        return a->duration > b->duration;
    }
    return a->id < b->id;
}

int collect_indices(Store *store, int mode, int *indices) {
    int n = 0;
    for (int i = 0; i < store->count; i += 1) {
        Condition *cond = &store->items[i];
        if (mode != FILTER_ALL && cond->status != mode) {
            continue;
        }
        indices[n] = i;
        n += 1;
    }
    return n;
}

static void insertion_sort(Store *store, int *indices, int n) {
    for (int i = 1; i < n; i += 1) {
        int key = indices[i];
        int j = i - 1;
        while (j >= 0 && rank_before(&store->items[key], &store->items[indices[j]])) {
            indices[j + 1] = indices[j];
            j -= 1;
        }
        indices[j + 1] = key;
    }
}

void handle_rank(Store *store, History *history, char **tokens, int count, Result *res) {
    (void)history;
    if (count < 2 || count > 3) {
        res_err(res, "ARGS");
        return;
    }
    int k = 0;
    if (!parse_strict_int(tokens[1], 1, 1000, &k)) {
        res_err(res, "RANGE");
        return;
    }
    int mode = FILTER_ALL;
    if (count == 3) {
        int valid = 0;
        mode = parse_filter(tokens[2], &valid);
        if (!valid) {
            res_err(res, "FILTER");
            return;
        }
    }
    if (store->count <= 0) {
        res_add(res, "COUNT 0");
        res->ok = 1;
        return;
    }
    int *indices = (int *)malloc(sizeof(int) * (size_t)store->count);
    if (indices == NULL) {
        res_err(res, "ARGS");
        return;
    }
    int n = collect_indices(store, mode, indices);
    insertion_sort(store, indices, n);
    int emitted = 0;
    for (int i = 0; i < n; i += 1) {
        if (emitted >= k) {
            break;
        }
        Condition *cond = &store->items[indices[i]];
        emitted += 1;
        res_add(res, "%d %d %s %d %d", emitted, cond->id, cond->name,
                cond->severity, cond->duration);
    }
    free(indices);
    res_add(res, "COUNT %d", emitted);
    res->ok = 1;
}

int best_index(Store *store, int *indices, int n) {
    if (n <= 0) {
        return -1;
    }
    int best = indices[0];
    for (int i = 1; i < n; i += 1) {
        if (rank_before(&store->items[indices[i]], &store->items[best])) {
            best = indices[i];
        }
    }
    return best;
}

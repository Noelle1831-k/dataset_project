#include "app.h"

void handle_stats(Store *store, History *history, char **tokens, int count, Result *res) {
    (void)history;
    if (count > 2) {
        res_err(res, "ARGS");
        return;
    }
    int mode = FILTER_ALL;
    if (count == 2) {
        int valid = 0;
        mode = parse_filter(tokens[1], &valid);
        if (!valid) {
            res_err(res, "FILTER");
            return;
        }
    }
    int *indices = NULL;
    int n = 0;
    if (store->count > 0) {
        indices = (int *)malloc(sizeof(int) * (size_t)store->count);
        if (indices == NULL) {
            res_err(res, "ARGS");
            return;
        }
        n = collect_indices(store, mode, indices);
    }
    if (n == 0) {
        res_add(res, "TOTAL 0");
        res_add(res, "ACTIVE 0");
        res_add(res, "RESOLVED 0");
        res_add(res, "LOGS 0");
        res_add(res, "SEV_SUM 0");
        res_add(res, "SEV_MAX 0");
        res_add(res, "SEV_MIN 0");
        res_add(res, "SEV_MEAN 0");
        res_add(res, "DUR_SUM 0");
        res_add(res, "DUR_MEAN 0");
        res_add(res, "TOP - -");
        if (indices != NULL) {
            free(indices);
        }
        res->ok = 1;
        return;
    }
    int active = 0;
    int resolved = 0;
    int logs = 0;
    int sevSum = 0;
    int sevMax = 0;
    int sevMin = 10;
    int durSum = 0;
    for (int i = 0; i < n; i += 1) {
        Condition *cond = &store->items[indices[i]];
        if (cond->status == STATUS_ACTIVE) {
            active += 1;
        } else {
            resolved += 1;
        }
        logs += cond->logCount;
        sevSum += cond->severity;
        durSum += cond->duration;
        if (cond->severity > sevMax) {
            sevMax = cond->severity;
        }
        if (cond->severity < sevMin) {
            sevMin = cond->severity;
        }
    }
    int sevMean = sevSum / n;
    int durMean = durSum / n;
    int topIdx = best_index(store, indices, n);
    Condition *top = &store->items[topIdx];
    res_add(res, "TOTAL %d", n);
    res_add(res, "ACTIVE %d", active);
    res_add(res, "RESOLVED %d", resolved);
    res_add(res, "LOGS %d", logs);
    res_add(res, "SEV_SUM %d", sevSum);
    res_add(res, "SEV_MAX %d", sevMax);
    res_add(res, "SEV_MIN %d", sevMin);
    res_add(res, "SEV_MEAN %d", sevMean);
    res_add(res, "DUR_SUM %d", durSum);
    res_add(res, "DUR_MEAN %d", durMean);
    res_add(res, "TOP %d %s", top->id, top->name);
    free(indices);
    res->ok = 1;
}

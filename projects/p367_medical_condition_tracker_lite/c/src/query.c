#include "app.h"

const char *status_name(int status) {
    if (status == STATUS_RESOLVED) {
        return "RESOLVED";
    }
    return "ACTIVE";
}

void handle_list(Store *store, History *history, char **tokens, int count, Result *res) {
    (void)history;
    if (count > 2) {
        res_err(res, "ARGS");
        return;
    }
    int mode = STATUS_ACTIVE;
    if (count == 2) {
        int valid = 0;
        mode = parse_filter(tokens[1], &valid);
        if (!valid) {
            res_err(res, "ARGS");
            return;
        }
    }
    int emitted = 0;
    for (int i = 0; i < store->count; i += 1) {
        Condition *cond = &store->items[i];
        if (mode != FILTER_ALL && cond->status != mode) {
            continue;
        }
        res_add(res, "%d %s %d %d %s %d", cond->id, cond->name, cond->severity,
                cond->duration, status_name(cond->status), cond->logCount);
        emitted += 1;
    }
    res_add(res, "COUNT %d", emitted);
    res->ok = 1;
}

void handle_trend(Store *store, History *history, char **tokens, int count, Result *res) {
    (void)history;
    if (count < 2 || count > 3) {
        res_err(res, "ARGS");
        return;
    }
    int cid = 0;
    if (!parse_positive(tokens[1], &cid)) {
        res_err(res, "ID");
        return;
    }
    int idx = store_find(store, cid);
    if (idx < 0) {
        res_err(res, "ID");
        return;
    }
    int window = 10;
    if (count == 3) {
        if (!parse_strict_int(tokens[2], 1, 100, &window)) {
            res_err(res, "RANGE");
            return;
        }
    }
    Condition *cond = &store->items[idx];
    int start = 0;
    if (cond->logCount > window) {
        start = cond->logCount - window;
    }
    int pos = 1;
    int first = 0;
    int last = 0;
    int seen = 0;
    for (int i = start; i < cond->logCount; i += 1) {
        int value = cond->logs[i].severity;
        res_add(res, "%d %d", pos, value);
        if (seen == 0) {
            first = value;
        }
        last = value;
        seen += 1;
        pos += 1;
    }
    int delta = 0;
    const char *direction = "flat";
    if (seen >= 1) {
        delta = last - first;
        if (delta > 0) {
            direction = "up";
        } else if (delta < 0) {
            direction = "down";
        }
    }
    res_add(res, "DELTA %d", delta);
    res_add(res, "DIR %s", direction);
    res->ok = 1;
}

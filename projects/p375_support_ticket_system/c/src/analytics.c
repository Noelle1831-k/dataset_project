#include "app.h"

int mean_minutes(const Store *store) {
    int total = 0;
    int index = 0;
    if (store->count == 0) {
        return 0;
    }
    while (index < store->count) {
        total += store->items[index].minutes;
        index += 1;
    }
    return total / store->count;
}

int median_minutes(const Store *store) {
    int values[MAX_TICKETS];
    int index = 0;
    int outer = 0;
    if (store->count == 0) {
        return 0;
    }
    while (index < store->count) {
        values[index] = store->items[index].minutes;
        index += 1;
    }
    while (outer < store->count) {
        int inner = outer + 1;
        while (inner < store->count) {
            if (values[inner] < values[outer]) {
                int swap = values[outer];
                values[outer] = values[inner];
                values[inner] = swap;
            }
            inner += 1;
        }
        outer += 1;
    }
    return values[store->count / 2];
}

void build_stats(const Store *store, Outcome *out) {
    int states[4] = {0, 0, 0, 0};
    int priorities[6] = {0, 0, 0, 0, 0, 0};
    int open = 0;
    int pending = 0;
    int escalations = 0;
    int index = 0;
    char line[MAX_LINE_LEN];
    Ticket ordered[MAX_TICKETS];
    outcome_init(out, 1);
    snprintf(line, sizeof line, "OK STATS %d", store->count);
    outcome_add(out, line);
    while (index < store->count) {
        const Ticket *item = &store->items[index];
        if (strcmp(item->state, "OPEN") == 0) {
            states[0] += 1;
        } else if (strcmp(item->state, "PENDING") == 0) {
            states[1] += 1;
        } else if (strcmp(item->state, "RESOLVED") == 0) {
            states[2] += 1;
        } else {
            states[3] += 1;
        }
        priorities[item->priority] += 1;
        escalations += item->escalated;
        index += 1;
    }
    open = states[0];
    pending = states[1];
    index = 0;
    while (index < 4) {
        snprintf(line, sizeof line, "STATUS %s %d", state_name(index), states[index]);
        outcome_add(out, line);
        index += 1;
    }
    index = 1;
    while (index <= 5) {
        snprintf(line, sizeof line, "PRIORITY %d %d", index, priorities[index]);
        outcome_add(out, line);
        index += 1;
    }
    snprintf(line, sizeof line, "MEAN_MINUTES %d", mean_minutes(store));
    outcome_add(out, line);
    snprintf(line, sizeof line, "MEDIAN_MINUTES %d", median_minutes(store));
    outcome_add(out, line);
    if (store->count > 0) {
        int count = store_snapshot(store, ordered);
        sort_items(ordered, count);
        snprintf(line, sizeof line, "MAX_SCORE %s %d", ordered[0].tid, score(&ordered[0]));
    } else {
        snprintf(line, sizeof line, "MAX_SCORE - 0");
    }
    outcome_add(out, line);
    snprintf(line, sizeof line, "UNRESOLVED %d", open + pending);
    outcome_add(out, line);
    snprintf(line, sizeof line, "ESCALATED %d", escalations);
    outcome_add(out, line);
}

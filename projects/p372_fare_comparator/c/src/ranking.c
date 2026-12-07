#include "app.h"

static int compare_rows(const void *left, const void *right) {
    const RankedRow *a = (const RankedRow *)left;
    const RankedRow *b = (const RankedRow *)right;
    if (a->total < b->total) {
        return -1;
    }
    if (a->total > b->total) {
        return 1;
    }
    return strcmp(a->id, b->id);
}

const char *compare_fares(Store *store, const CompareArgs *args, RankedRow *rows, int *row_count) {
    *row_count = 0;
    if (!valid_id(args->trip_id)) {
        return "ID";
    }
    Trip *trip = find_trip(store, args->trip_id);
    if (trip == NULL) {
        return "TRIP_NOT_FOUND";
    }
    Plan plans[MAX_PLANS];
    int plan_count = visible_plans(store, args->mode, plans);
    if (plan_count == 0) {
        return "NO_PLANS";
    }
    int i = 0;
    while (i < plan_count) {
        strncpy(rows[i].id, plans[i].id, MAX_ID);
        rows[i].id[MAX_ID] = '\0';
        strncpy(rows[i].mode, plans[i].mode, 11);
        rows[i].mode[11] = '\0';
        rows[i].total = compute_total(&plans[i], trip);
        i += 1;
    }
    qsort(rows, (size_t)plan_count, sizeof(RankedRow), compare_rows);
    if (plan_count > MAX_LIMIT) {
        plan_count = MAX_LIMIT;
    }
    if (plan_count > args->limit) {
        plan_count = args->limit;
    }
    *row_count = plan_count;
    return NULL;
}

void ranks_with_ties(const RankedRow *rows, int count, int *ranks) {
    long long last_total = 0;
    int rank = 0;
    int i = 0;
    while (i < count) {
        if (i == 0 || rows[i].total != last_total) {
            rank = i + 1;
            last_total = rows[i].total;
        }
        ranks[i] = rank;
        i += 1;
    }
}

int best_row(const RankedRow *rows, int count) {
    if (count == 0) {
        return -1;
    }
    int best = 0;
    int i = 1;
    while (i < count) {
        if (rows[i].total < rows[best].total ||
            (rows[i].total == rows[best].total && strcmp(rows[i].id, rows[best].id) < 0)) {
            best = i;
        }
        i += 1;
    }
    return best;
}

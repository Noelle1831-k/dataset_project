#include "app.h"

static int rank_order(const void *left_raw, const void *right_raw) {
    const Routine *left = (const Routine *)left_raw;
    const Routine *right = (const Routine *)right_raw;
    int left_score = routine_score(left);
    int right_score = routine_score(right);
    if (left_score != right_score) {
        return right_score - left_score;
    }
    if (left->duration != right->duration) {
        return left->duration - right->duration;
    }
    return strcmp(left->rid, right->rid);
}

static int id_order(const void *left_raw, const void *right_raw) {
    const char *left = (const char *)left_raw;
    const char *right = (const char *)right_raw;
    return strcmp(left, right);
}

int cmd_top(Store *store, char **argv, int argc, char *out, int cap, Error *err) {
    int limit = 0;
    if (!need_args(argc, 1, err)) {
        return 0;
    }
    if (!parse_int(argv[0], 1, 100, &limit, err)) {
        return 0;
    }
    Routine records[MAX_ROUTINES];
    for (int i = 0; i < store->count; i += 1) {
        records[i] = store->items[i];
    }
    qsort(records, (size_t)store->count, sizeof(Routine), rank_order);
    int take = store->count < limit ? store->count : limit;
    int len = 0;
    char line[64];
    snprintf(line, sizeof(line), "TOP %d", take);
    append_str(out, cap, &len, line);
    for (int i = 0; i < take; i += 1) {
        snprintf(line, sizeof(line), " %s %d", records[i].rid, routine_score(&records[i]));
        append_str(out, cap, &len, line);
    }
    return 1;
}

int cmd_plan(Store *store, char **argv, int argc, char *out, int cap, Error *err) {
    int budget = 0;
    if (!need_args(argc, 1, err)) {
        return 0;
    }
    if (!parse_int(argv[0], 0, 1440, &budget, err)) {
        return 0;
    }
    if (store->count == 0 || budget == 0) {
        int len = 0;
        append_str(out, cap, &len, "PLAN 0 0 0 -");
        return 1;
    }
    int count = store->count;
    int width = budget + 1;
    size_t cells = (size_t)(count + 1) * (size_t)width;
    int *table = (int *)calloc(cells, sizeof(int));
    if (table == NULL) {
        return set_error(err, "ERR RANGE");
    }
    for (int i = 1; i <= count; i += 1) {
        const Routine *item = &store->items[i - 1];
        int value = item->priority * 100 + item->energy;
        int span = item->duration;
        for (int room = 0; room < width; room += 1) {
            int best = table[(i - 1) * width + room];
            if (room >= span) {
                int taken = table[(i - 1) * width + (room - span)] + value;
                if (taken > best) {
                    best = taken;
                }
            }
            table[i * width + room] = best;
        }
    }
    char chosen[MAX_ROUTINES][17];
    int taken_count = 0;
    int room = budget;
    for (int i = count; i > 0; i -= 1) {
        if (table[i * width + room] == table[(i - 1) * width + room]) {
            continue;
        }
        const Routine *item = &store->items[i - 1];
        snprintf(chosen[taken_count], sizeof(chosen[taken_count]), "%s", item->rid);
        taken_count += 1;
        room -= item->duration;
    }
    qsort(chosen, (size_t)taken_count, sizeof(chosen[0]), id_order);
    int total = table[count * width + budget];
    int used = budget - room;
    free(table);
    int len = 0;
    char line[64];
    snprintf(line, sizeof(line), "PLAN %d %d %d ", total, used, taken_count);
    append_str(out, cap, &len, line);
    if (taken_count == 0) {
        append_str(out, cap, &len, "-");
        return 1;
    }
    for (int i = 0; i < taken_count; i += 1) {
        if (i > 0) {
            append_str(out, cap, &len, ",");
        }
        append_str(out, cap, &len, chosen[i]);
    }
    return 1;
}

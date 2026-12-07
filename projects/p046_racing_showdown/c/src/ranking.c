#include "app.h"

typedef struct {
    char id[ID_BUF];
    long long score;
    long long time;
} RankRow;

static int compare_rank(const void *leftv, const void *rightv) {
    const RankRow *left = (const RankRow *)leftv;
    const RankRow *right = (const RankRow *)rightv;
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    if (left->time != right->time) {
        return left->time < right->time ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

static size_t build_rows(Garage *garage, RankRow *rows) {
    size_t count = 0;
    size_t i = 0;
    while (i < garage->race_count) {
        RaceEntry *entry = &garage->races[i];
        size_t slot = 0;
        bool found = false;
        while (slot < count) {
            if (strcmp(rows[slot].id, entry->id) == 0) {
                found = true;
                break;
            }
            slot += 1;
        }
        if (!found) {
            if (count >= MAX_CARS) {
                i += 1;
                continue;
            }
            snprintf(rows[count].id, ID_BUF, "%s", entry->id);
            rows[count].score = entry->score;
            rows[count].time = entry->time;
            count += 1;
        } else if (entry->score > rows[slot].score) {
            rows[slot].score = entry->score;
            rows[slot].time = entry->time;
        } else if (entry->score == rows[slot].score &&
                   entry->time < rows[slot].time) {
            rows[slot].time = entry->time;
        }
        i += 1;
    }
    return count;
}

void cmd_rank(Garage *garage, const ArgList *args, Buffer *out) {
    if (args->count != 1) {
        buffer_append(out, "ERR BAD_ARG");
        return;
    }
    long long k = 0;
    if (!parse_int(args->items[0], &k)) {
        buffer_append(out, "ERR BAD_ARG");
        return;
    }
    if (!in_range(k, 1, 50)) {
        buffer_append(out, "ERR BAD_ARG");
        return;
    }
    RankRow rows[MAX_CARS];
    size_t count = build_rows(garage, rows);
    if (count > 1) {
        qsort(rows, count, sizeof(RankRow), compare_rank);
    }
    size_t limit = (size_t)k;
    if (limit > count) {
        limit = count;
    }
    size_t index = 0;
    while (index < limit) {
        if (index > 0) {
            buffer_append(out, "\n");
        }
        buffer_appendf(out, "%zu %s %lld %lld", index + 1, rows[index].id,
                       rows[index].score, rows[index].time);
        index += 1;
    }
    if (limit > 0) {
        buffer_append(out, "\n");
    }
    buffer_appendf(out, "END RANK %zu", limit);
}

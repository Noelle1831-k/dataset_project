#include "app.h"

typedef struct {
    const char *id;
    long long unacked;
    long long total;
    long long score;
} RankRow;

static int compare_rows(const void *left_ptr, const void *right_ptr) {
    const RankRow *left = (const RankRow *)left_ptr;
    const RankRow *right = (const RankRow *)right_ptr;
    if (left->unacked != right->unacked) {
        return left->unacked > right->unacked ? -1 : 1;
    }
    if (left->total != right->total) {
        return left->total > right->total ? -1 : 1;
    }
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

void rank_series(State *state, const TokenList *tokens, char *out, int cap) {
    if (tokens->count != 2) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    int ok = 0;
    long long limit = parse_int(tokens->items[1], &ok);
    if (!ok) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (limit < 1 || limit > 100) {
        snprintf(out, (size_t)cap, "ERR RANGE");
        return;
    }
    if (state->series_count == 0) {
        snprintf(out, (size_t)cap, "OK RANK none");
        return;
    }
    RankRow *rows = malloc(sizeof(RankRow) * (size_t)state->series_count);
    if (rows == NULL) {
        snprintf(out, (size_t)cap, "ERR FULL");
        return;
    }
    for (int i = 0; i < state->series_count; i += 1) {
        RankRow *row = &rows[i];
        row->id = state->series[i].id;
        row->unacked = 0;
        row->total = 0;
        row->score = 0;
        for (int j = 0; j < state->anomaly_count; j += 1) {
            Anomaly *item = &state->anomalies[j];
            if (strcmp(item->sid, row->id) != 0) {
                continue;
            }
            row->total += 1;
            row->score += item->score;
            if (!item->acked) {
                row->unacked += 1;
            }
        }
    }
    qsort(rows, (size_t)state->series_count, sizeof(RankRow), compare_rows);
    int count = (int)limit;
    if (count > state->series_count) {
        count = state->series_count;
    }
    int used = 0;
    for (int i = 0; i < count; i += 1) {
        if (i > 0) {
            used += snprintf(out + used, (size_t)(cap - used), "\n");
        }
        used += snprintf(out + used, (size_t)(cap - used),
                         "RANK %s %lld %lld %lld", rows[i].id,
                         rows[i].unacked, rows[i].total, rows[i].score);
    }
    free(rows);
}

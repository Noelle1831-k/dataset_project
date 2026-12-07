#include "app.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int rank_cmp(const void *pa, const void *pb) {
    const RankRow *a = (const RankRow *)pa;
    const RankRow *b = (const RankRow *)pb;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->pos != b->pos) {
        return a->pos > b->pos ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int ordered_rows(const RaceState *state, RankRow rows[MAX_VEHICLES]) {
    int count = state->vehicle_count;
    for (int i = 0; i < count; ++i) {
        const Vehicle *veh = &state->vehicles[i];
        rows[i].score = vehicle_score(veh, state->track_len);
        rows[i].pos = veh->pos;
        rows[i].speed = veh->speed;
        snprintf(rows[i].id, sizeof(rows[i].id), "%s", veh->id);
    }
    if (count > 1) {
        qsort(rows, (size_t)count, sizeof(RankRow), rank_cmp);
    }
    return count;
}

const char *leader_id(const RaceState *state) {
    if (state->vehicle_count == 0) {
        return "-";
    }
    RankRow rows[MAX_VEHICLES];
    ordered_rows(state, rows);
    return rows[0].id;
}

void apply_rank(RaceState *state, int count, char tokens[][TOKEN_MAX], Lines *out) {
    if (count > 1) {
        push_line(out, "ERR ARGS");
        return;
    }
    int limit = RANK_LIMIT;
    if (count == 1) {
        int val = 0;
        if (!parse_int(tokens[0], &val)) {
            push_line(out, "ERR ARGS");
            return;
        }
        if (val < 1 || val > RANK_LIMIT) {
            push_line(out, "ERR RANGE");
            return;
        }
        limit = val;
    }
    if (state->vehicle_count == 0) {
        push_line(out, "ERR EMPTY");
        return;
    }
    RankRow rows[MAX_VEHICLES];
    int total = ordered_rows(state, rows);
    int shown = limit < total ? limit : total;
    char buf[LINE_MAX_LEN];
    snprintf(buf, sizeof(buf), "RANK %d", shown);
    push_line(out, buf);
    for (int i = 0; i < shown; ++i) {
        snprintf(buf, sizeof(buf), "%d %s %d %d %d", i + 1, rows[i].id, rows[i].score,
                 rows[i].pos, rows[i].speed);
        push_line(out, buf);
    }
}

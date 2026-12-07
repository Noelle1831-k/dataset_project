#include "common.h"

static int cmp_int(const void *lhs, const void *rhs) {
    int a = *(const int *)lhs;
    int b = *(const int *)rhs;
    if (a == b) {
        return 0;
    }
    return a < b ? -1 : 1;
}

int srch_distances(const Registry *reg, int *vals) {
    for (int i = 0; i < reg->arrow_count; i++) {
        vals[i] = dom_manhattan(reg->arrows[i].x, reg->arrows[i].y,
                                reg->goal_x, reg->goal_y);
    }
    qsort(vals, (size_t)reg->arrow_count, sizeof(int), cmp_int);
    return reg->arrow_count;
}

void srch_histogram(const Registry *reg, int hist[4]) {
    for (int i = 0; i < 4; i++) {
        hist[i] = 0;
    }
    for (int i = 0; i < reg->arrow_count; i++) {
        hist[reg->arrows[i].dir]++;
    }
}

const char *met_grade(int score) {
    if (score >= 9500) {
        return "A";
    }
    if (score >= 8500) {
        return "B";
    }
    if (score >= 7000) {
        return "C";
    }
    if (score >= 5000) {
        return "D";
    }
    return "E";
}

void met_stats(const Registry *reg, char *out, size_t out_size) {
    int vals[MAX_ARROWS];
    int count = srch_distances(reg, vals);
    int hist[4];
    srch_histogram(reg, hist);
    if (count == 0) {
        snprintf(out, out_size,
                 "STATS arrows=0 mean_x100=0 median=0 p90=0 outliers=0 "
                 "up=0 right=0 down=0 left=0");
        return;
    }
    int total = 0;
    for (int i = 0; i < count; i++) {
        total += vals[i];
    }
    int mean = (total * 100) / count;
    int median = 0;
    if (count % 2 == 1) {
        median = vals[count / 2];
    } else {
        median = (vals[count / 2 - 1] + vals[count / 2]) / 2;
    }
    int p90 = vals[(9 * count) / 10 < count - 1 ? (9 * count) / 10 : count - 1];
    int outliers = 0;
    for (int i = 0; i < count; i++) {
        if (vals[i] > 2 * median) {
            outliers++;
        }
    }
    snprintf(out, out_size,
             "STATS arrows=%d mean_x100=%d median=%d p90=%d outliers=%d "
             "up=%d right=%d down=%d left=%d",
             count, mean, median, p90, outliers,
             hist[0], hist[1], hist[2], hist[3]);
}

void met_state(const Registry *reg, char *out, size_t out_size) {
    if (!reg->active) {
        snprintf(out, out_size, "STATE active=0");
        return;
    }
    snprintf(out, out_size,
             "STATE size=%d pos=%d,%d start=%d,%d goal=%d,%d arrows=%d "
             "walls=%d ticks=%d steps=%d status=%s",
             reg->size, reg->pos_x, reg->pos_y, reg->start_x, reg->start_y,
             reg->goal_x, reg->goal_y, reg->arrow_count, reg->wall_count,
             reg->ticks, reg->steps, dom_status_name(reg->status));
}

void met_eval(const Registry *reg, char *out, size_t out_size) {
    int dist = dom_manhattan(reg->pos_x, reg->pos_y, reg->goal_x, reg->goal_y);
    int score = 10000 - 300 * reg->arrow_count - 50 * reg->ticks - 25 * dist;
    if (score < 0) {
        score = 0;
    }
    int optimal = dom_manhattan(reg->start_x, reg->start_y,
                                reg->goal_x, reg->goal_y);
    int efficiency = 0;
    if (reg->ticks != 0) {
        efficiency = (optimal * 10000) / reg->ticks;
        if (efficiency > 10000) {
            efficiency = 10000;
        }
    }
    snprintf(out, out_size,
             "EVAL arrows=%d ticks=%d dist=%d score=%d grade=%s optimal=%d "
             "efficiency=%d",
             reg->arrow_count, reg->ticks, dist, score, met_grade(score),
             optimal, efficiency);
}

#include "common.h"

#include <stdarg.h>

void out_push(LineBuf *buf, const char *fmt, ...) {
    if (buf->count >= OUT_MAX) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf->items[buf->count], OUT_LINE_MAX, fmt, args);
    va_end(args);
    buf->count++;
}

int64_t met_mean(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int i = 0; i < count; i++) {
        total += values[i];
    }
    return total / (int64_t)count;
}

static int compare_i64(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

int64_t met_lower_median(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t local[MAX_UNITS];
    for (int i = 0; i < count; i++) {
        local[i] = values[i];
    }
    qsort(local, (size_t)count, sizeof(int64_t), compare_i64);
    return local[(count - 1) / 2];
}

int met_ready_count(const Unit *rows, int count) {
    int total = 0;
    for (int i = 0; i < count; i++) {
        if (rows[i].morale >= 20 && rows[i].strength >= 25) {
            total++;
        }
    }
    return total;
}

void met_digest(const Board *board, LineBuf *out) {
    Unit rows[MAX_UNITS];
    int count = 0;
    for (int i = 0; i < board->count; i++) {
        if (board->units[i].active) {
            rows[count] = board->units[i];
            count++;
        }
    }
    out_push(out, "REPORT tick=%" PRId64 " zones=%d active=%d", board->tick, board->zones, count);
    for (int side = 0; side < 2; side++) {
        int units = 0;
        int64_t strength = 0;
        int64_t morale = 0;
        for (int i = 0; i < count; i++) {
            if (rows[i].side == side) {
                units++;
                strength += rows[i].strength;
                morale += rows[i].morale;
            }
        }
        out_push(out, "FORCE side=%s units=%d str=%" PRId64 " morale=%" PRId64,
                 dom_side_name(side), units, strength, morale);
    }
    int64_t strengths[MAX_UNITS];
    int64_t morales[MAX_UNITS];
    for (int i = 0; i < count; i++) {
        strengths[i] = rows[i].strength;
        morales[i] = rows[i].morale;
    }
    out_push(out, "STATS n=%d str_mean=%" PRId64 " str_median=%" PRId64
             " morale_mean=%" PRId64 " ready=%d", count, met_mean(strengths, count),
             met_lower_median(strengths, count), met_mean(morales, count),
             met_ready_count(rows, count));
    int64_t blue = reg_total_str(board, SIDE_BLUE);
    int64_t red = reg_total_str(board, SIDE_RED);
    if (blue == 0 && red == 0) {
        out_push(out, "LEADER side=NONE str=0");
    } else if (blue >= red) {
        out_push(out, "LEADER side=BLUE str=%" PRId64, blue);
    } else {
        out_push(out, "LEADER side=RED str=%" PRId64, red);
    }
}

void met_render_units(const Unit *rows, int count, LineBuf *out) {
    Unit ordered[MAX_UNITS];
    for (int i = 0; i < count; i++) {
        ordered[i] = rows[i];
    }
    srch_sort(ordered, count);
    char line[OUT_LINE_MAX];
    for (int i = 0; i < count; i++) {
        dom_render_unit(&ordered[i], line, sizeof(line));
        out_push(out, "%s", line);
    }
    out_push(out, "COUNT n=%d", count);
}

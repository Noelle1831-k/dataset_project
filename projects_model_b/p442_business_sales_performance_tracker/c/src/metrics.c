#include "common.h"
#include <stdarg.h>

static void append_text(char *out, size_t cap, size_t *used, const char *text) {
    size_t length = strlen(text);
    if (*used + length >= cap) length = cap - *used - 1;
    memcpy(out + *used, text, length);
    *used += length;
    out[*used] = '\0';
}

static void append_number(char *out, size_t cap, size_t *used, int64_t value) {
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "%" PRId64, value);
    append_text(out, cap, used, buffer);
}

int met_render_sales(const Sale *rows, size_t count, char *out, size_t cap) {
    size_t index, used = 0;
    out[0] = '\0';
    if (count == 0) {
        snprintf(out, cap, "NONE count=0");
        return ST_OK;
    }
    for (index = 0; index < count; index += 1) {
        if (index != 0) append_text(out, cap, &used, "\n");
        append_text(out, cap, &used, "REC id=");
        append_text(out, cap, &used, rows[index].id);
        append_text(out, cap, &used, " rep=");
        append_text(out, cap, &used, rows[index].rep);
        append_text(out, cap, &used, " region=");
        append_text(out, cap, &used, rows[index].region);
        append_text(out, cap, &used, " status=");
        append_text(out, cap, &used, dom_status(&rows[index]));
        append_text(out, cap, &used, " amount=");
        append_number(out, cap, &used, rows[index].amount);
    }
    return ST_OK;
}

int met_report(const Registry *reg, const char *rep, char *out, size_t cap) {
    Sale sales[RECORDS_MAX];
    int64_t amounts[RECORDS_MAX];
    int64_t revenue = 0;
    int64_t goal = 0, average, median, bps = 0;
    size_t count = 0, closed = 0, open = 0, index;
    int has_goal;
    reg_sales_for(reg, rep, sales, RECORDS_MAX, &count);
    has_goal = reg_goal(reg, rep, &goal);
    if (count == 0 && !has_goal) {
        snprintf(out, cap, "ERR EMPTY");
        return ST_EMPTY;
    }
    for (index = 0; index < count; index += 1) {
        if (sales[index].closed) {
            amounts[closed++] = sales[index].amount;
            revenue += sales[index].amount;
        } else {
            open += 1;
        }
    }
    average = closed == 0 ? 0 : revenue / (int64_t)closed;
    median = dom_median(amounts, closed);
    if (!has_goal) {
        snprintf(out, cap,
                 "REPORT rep=%s deals=%zu open=%zu closed=%zu revenue=%" PRId64
                 " avg=%" PRId64 " median=%" PRId64 " goal=- bps=- status=NO_GOAL",
                 rep, count, open, closed, revenue, average, median);
        return ST_OK;
    }
    bps = revenue * 10000 / goal;
    snprintf(out, cap,
             "REPORT rep=%s deals=%zu open=%zu closed=%zu revenue=%" PRId64
             " avg=%" PRId64 " median=%" PRId64 " goal=%" PRId64
             " bps=%" PRId64 " status=%s",
             rep, count, open, closed, revenue, average, median, goal, bps,
             bps >= 10000 ? "ON_TRACK" : "BEHIND");
    return ST_OK;
}

int met_board(const Registry *reg, size_t rank, const BoardRow *row, char *out, size_t cap) {
    int64_t goal = 0, bps;
    int has_goal = reg_goal(reg, row->rep, &goal);
    if (!has_goal) {
        snprintf(out, cap,
                 "BOARD rank=%zu rep=%s revenue=%" PRId64 " deals=%zu goal=- bps=-",
                 rank, row->rep, row->revenue, row->deals);
        return ST_OK;
    }
    bps = row->revenue * 10000 / goal;
    snprintf(out, cap,
             "BOARD rank=%zu rep=%s revenue=%" PRId64 " deals=%zu goal=%" PRId64
             " bps=%" PRId64, rank, row->rep, row->revenue, row->deals, goal, bps);
    return ST_OK;
}

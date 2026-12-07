#include "app.h"

#define POWER_MAX 10000

typedef struct {
    int all_lanes;
    int lane;
    int low;
    int high;
} Filter;

static int parse_filter(char tokens[][TOKEN_MAX], int argc, int lanes, Filter *filter) {
    if (argc != 3) {
        return 0;
    }
    int low = 0;
    int high = 0;
    if (!parse_int(tokens[1], &low) || !parse_int(tokens[2], &high)) {
        return 0;
    }
    if (!in_range(low, 0, POWER_MAX) || !in_range(high, 0, POWER_MAX) || low > high) {
        return 0;
    }
    filter->low = low;
    filter->high = high;
    filter->lane = 0;
    char upper[TOKEN_MAX];
    upper_copy(tokens[0], upper, TOKEN_MAX);
    filter->all_lanes = strcmp(upper, "ALL") == 0;
    if (!filter->all_lanes) {
        if (!parse_int(tokens[0], &filter->lane)) {
            return 0;
        }
        if (!in_range(filter->lane, 0, lanes - 1)) {
            return 0;
        }
    }
    return 1;
}

static int matches(const Strategy *strat, const Filter *filter) {
    if (!filter->all_lanes && strat->lane != filter->lane) {
        return 0;
    }
    if (strat->power < filter->low || strat->power > filter->high) {
        return 0;
    }
    return 1;
}

void run_query(Store *store, char tokens[][TOKEN_MAX], int argc, Output *out) {
    static Strategy rows[MAX_ITEMS];
    static Strategy selected[MAX_ITEMS];
    char buf[OUT_LEN];
    Filter filter;
    if (!parse_filter(tokens, argc, store->lanes, &filter)) {
        out_push(out, "ERR ARG");
        return;
    }
    int n = store_ordered(store, rows);
    int keep = 0;
    for (int i = 0; i < n; i += 1) {
        if (matches(&rows[i], &filter)) {
            selected[keep] = rows[i];
            keep += 1;
        }
    }
    order_rows(selected, keep);
    for (int i = 0; i < keep; i += 1) {
        Strategy *strat = &selected[i];
        snprintf(buf, sizeof(buf), "ROW %d %s %d %d %d %d %d", strat->sid, strat->name, strat->lane,
                 strat->power, strat->games, strat->wins, strat->turns);
        out_push(out, buf);
    }
    snprintf(buf, sizeof(buf), "END %d", keep);
    out_push(out, buf);
}

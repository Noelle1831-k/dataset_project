#include "app.h"

ll net_total(const State *state) {
    return state->total_rev - state->total_opex;
}

static int compare_ll(const void *left, const void *right) {
    ll a = *(const ll *)left;
    ll b = *(const ll *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

ll median_net(const State *state) {
    if (state->net_count <= 0) {
        return 0;
    }
    ll ordered[MAX_NETS];
    memcpy(ordered, state->nets, sizeof(ll) * (size_t)state->net_count);
    qsort(ordered, (size_t)state->net_count, sizeof(ll), compare_ll);
    int index = (state->net_count - 1) / 2;
    return ordered[index];
}

ll runway_ticks(const State *state) {
    ll burn = tick_opex(state) - tick_revenue(state);
    if (burn <= 0) {
        return 9999;
    }
    if (state->cash <= 0) {
        return 0;
    }
    return state->cash / burn;
}

void stats_lines(const State *state, Lines *out) {
    lines_reset(out);
    ll net = net_total(state);
    ll average = state->ticks > 0 ? trunc_div(net, state->ticks) : 0;
    snprintf(out->lines[0], LINE_LEN, "STATS %lld", state->ticks);
    snprintf(out->lines[1], LINE_LEN, "REVENUE %lld", state->total_rev);
    snprintf(out->lines[2], LINE_LEN, "OPEX %lld", state->total_opex);
    snprintf(out->lines[3], LINE_LEN, "INVESTED %lld", state->invested);
    snprintf(out->lines[4], LINE_LEN, "NET %lld", net);
    snprintf(out->lines[5], LINE_LEN, "AVG %lld", average);
    snprintf(out->lines[6], LINE_LEN, "MEDIAN %lld", median_net(state));
    snprintf(out->lines[7], LINE_LEN, "BEST %lld", state->best);
    snprintf(out->lines[8], LINE_LEN, "WORST %lld", state->worst);
    snprintf(out->lines[9], LINE_LEN, "CASH %lld", state->cash);
    snprintf(out->lines[10], LINE_LEN, "RUNWAY %lld", runway_ticks(state));
    out->count = 11;
}

ll valuation_of(const State *state) {
    ll level_sum = 0;
    int code = 0;
    while (code < DEPT_COUNT) {
        level_sum += state->levels[code];
        code += 1;
    }
    return state->cash + net_total(state) * 4 + level_sum * 250000;
}

const char *grade_for(ll valuation) {
    if (valuation >= 10000000) {
        return "AAA";
    }
    if (valuation >= 4000000) {
        return "AA";
    }
    if (valuation >= 1000000) {
        return "A";
    }
    if (valuation >= 0) {
        return "BBB";
    }
    if (valuation >= -5000000) {
        return "B";
    }
    return "C";
}

void eval_lines(const State *state, Lines *out) {
    lines_reset(out);
    ll valuation = valuation_of(state);
    snprintf(out->lines[0], LINE_LEN, "EVAL %lld %s", valuation, grade_for(valuation));
    out->count = 1;
}

#include "app.h"

static int risk_compare(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void analytics_stats(const State *state, char *out, size_t capacity) {
    int risks[MAX_DEVICES];
    int total = state->count;
    int active = query_count_status(state, 0);
    int quarantined = query_count_status(state, 1);
    int scans = 0;
    int risk_sum = 0;
    int trust_sum = 0;
    int max_risk = 0;
    for (int i = 0; i < total; i += 1) {
        scans += state->items[i].scans;
        risk_sum += state->items[i].risk;
        trust_sum += state->items[i].trust;
        risks[i] = state->items[i].risk;
        if (state->items[i].risk > max_risk) {
            max_risk = state->items[i].risk;
        }
    }
    int risk_avg = total > 0 ? risk_sum / total : 0;
    int trust_avg = total > 0 ? trust_sum / total : 0;
    int median = 0;
    if (total > 0) {
        qsort(risks, (size_t)total, sizeof(int), risk_compare);
        median = risks[(total - 1) / 2];
    }
    snprintf(out, capacity, "STATS %d %d %d %d %d %d %d %d %d", total,
             active, quarantined, scans, risk_sum, risk_avg, trust_avg,
             max_risk, median);
}

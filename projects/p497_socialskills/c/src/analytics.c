#include "app.h"

long long mean_of(const int *values, int count) {
    if (count == 0) {
        return 0;
    }
    long long total = 0;
    for (int pos = 0; pos < count; pos += 1) {
        total += values[pos];
    }
    return total / count;
}

void stat_totals(const Store *store, long long *minutes, long long *xp) {
    long long sum_minutes = 0;
    long long sum_xp = 0;
    for (int pos = 0; pos < store->count; pos += 1) {
        sum_minutes += store->items[pos].minutes;
        sum_xp += store->items[pos].xp;
    }
    *minutes = sum_minutes;
    *xp = sum_xp;
}

void leader_of(const Store *store, char *out_id, int out_size, long long *out_total) {
    User view[MAX_USERS];
    int total = sorted_users(store, view, MAX_USERS);
    snprintf(out_id, (size_t)out_size, "-");
    long long best = 0;
    for (int pos = 0; pos < total; pos += 1) {
        long long score = user_total(&view[pos]);
        if (score > best) {
            best = score;
            snprintf(out_id, (size_t)out_size, "%s", view[pos].uid);
        }
    }
    *out_total = best;
}

void goal_totals(const Store *store, int *achieved, int *defined) {
    int hits = 0;
    int set = 0;
    for (int pos = 0; pos < store->count; pos += 1) {
        hits += ready_count(&store->items[pos]);
        for (int skill = 0; skill < SKILL_COUNT; skill += 1) {
            if (store->items[pos].goals[skill] > 0) {
                set += 1;
            }
        }
    }
    *achieved = hits;
    *defined = set;
}

void stats_report(const Store *store, int depth, char lines[][LINE_LEN], int *line_count) {
    int used = 0;
    int count = store_count(store);
    snprintf(lines[used], LINE_LEN, "USERS %d", count);
    used += 1;
    long long minutes = 0;
    long long xp = 0;
    stat_totals(store, &minutes, &xp);
    snprintf(lines[used], LINE_LEN, "MINUTES %lld", minutes);
    used += 1;
    snprintf(lines[used], LINE_LEN, "XP %lld", xp);
    used += 1;
    char leader_id[24];
    long long leader_total = 0;
    leader_of(store, leader_id, 24, &leader_total);
    snprintf(lines[used], LINE_LEN, "LEADER %s %lld", leader_id, leader_total);
    used += 1;
    int averages[SKILL_COUNT];
    for (int skill = 0; skill < SKILL_COUNT; skill += 1) {
        int values[MAX_USERS];
        int size = 0;
        for (int pos = 0; pos < store->count; pos += 1) {
            values[size] = store->items[pos].scores[skill];
            size += 1;
        }
        averages[skill] = (int)mean_of(values, count);
    }
    snprintf(lines[used], LINE_LEN, "AVG %d %d %d", averages[0], averages[1], averages[2]);
    used += 1;
    int achieved = 0;
    int defined = 0;
    goal_totals(store, &achieved, &defined);
    snprintf(lines[used], LINE_LEN, "GOALS %d %d", achieved, defined);
    used += 1;
    snprintf(lines[used], LINE_LEN, "ACTIVE %d %d %d", active_count(store, 0), active_count(store, 1), active_count(store, 2));
    used += 1;
    snprintf(lines[used], LINE_LEN, "HISTORY %d", depth);
    used += 1;
    *line_count = used;
}

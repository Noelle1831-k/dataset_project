#include "common.h"

#include <stdarg.h>

void fmt_line(char *out, size_t cap, size_t *used, const char *fmt, ...) {
    if (*used >= cap) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    int written = vsnprintf(out + *used, cap - *used, fmt, args);
    va_end(args);
    if (written < 0) {
        return;
    }
    if ((size_t)written >= cap - *used) {
        *used = cap - 1;
        return;
    }
    *used += (size_t)written;
}

int64_t met_median(const int64_t *costs, int n) {
    if (n <= 0) {
        return 0;
    }
    int64_t ordered[MAX_ENTRIES];
    memcpy(ordered, costs, (size_t)n * sizeof(int64_t));
    for (int index = 1; index < n; index++) {
        int64_t key = ordered[index];
        int slot = index - 1;
        while (slot >= 0 && ordered[slot] > key) {
            ordered[slot + 1] = ordered[slot];
            slot--;
        }
        ordered[slot + 1] = key;
    }
    if (n % 2 == 1) {
        return ordered[n / 2];
    }
    return (ordered[n / 2 - 1] + ordered[n / 2]) / 2;
}

int64_t met_percentile(const int64_t *costs, int n, int percent) {
    if (n <= 0) {
        return 0;
    }
    int64_t ordered[MAX_ENTRIES];
    memcpy(ordered, costs, (size_t)n * sizeof(int64_t));
    for (int index = 1; index < n; index++) {
        int64_t key = ordered[index];
        int slot = index - 1;
        while (slot >= 0 && ordered[slot] > key) {
            ordered[slot + 1] = ordered[slot];
            slot--;
        }
        ordered[slot + 1] = key;
    }
    int position = ((n - 1) * percent) / 100;
    return ordered[position];
}

StatusCode met_report(Registry *reg, char *out, size_t cap, const char **err) {
    Experience *items[MAX_ENTRIES];
    int count = reg_collect(reg, items, MAX_ENTRIES);
    if (count == 0) {
        *err = "EMPTY";
        return ST_EMPTY;
    }
    int64_t total_cost = 0;
    int64_t total_revenue = 0;
    int64_t total_slots = 0;
    int64_t capacity = 0;
    int64_t rating_sum = 0;
    int64_t active = 0;
    int64_t paused = 0;
    int64_t costs[MAX_ENTRIES];
    for (int index = 0; index < count; index++) {
        const Experience *exp = items[index];
        total_cost += exp->cost;
        total_revenue += exp->revenue;
        total_slots += exp->slots;
        capacity += exp->slots + exp->bookings;
        rating_sum += dom_rating_bp(exp);
        costs[index] = exp->cost;
        if (strcmp(exp->status, "active") == 0) {
            active++;
        } else if (strcmp(exp->status, "paused") == 0) {
            paused++;
        }
    }
    int64_t mean_cost = total_cost / count;
    int64_t outliers = 0;
    for (int index = 0; index < count; index++) {
        if (items[index]->cost > mean_cost * 2) {
            outliers++;
        }
    }
    size_t used = 0;
    out[0] = '\0';
    fmt_line(out, cap, &used,
             "REPORT count=%d active=%" PRId64 " paused=%" PRId64
             " slots=%" PRId64 " capacity=%" PRId64 " cost=%" PRId64
             " revenue=%" PRId64 " mean_cost=%" PRId64 " median_cost=%" PRId64
             " p90_cost=%" PRId64 " mean_rating_bp=%" PRId64 " outliers=%" PRId64 "\n",
             count, active, paused, total_slots, capacity, total_cost, total_revenue,
             mean_cost, met_median(costs, count), met_percentile(costs, count, 90),
             rating_sum / count, outliers);
    return ST_OK;
}

#include "common.h"

int64_t met_isqrt(int64_t value) {
    if (value <= 0) {
        return 0;
    }
    int64_t root = value;
    int64_t guess = (root + 1) / 2;
    while (guess < root) {
        root = guess;
        guess = (root + value / root) / 2;
    }
    return root;
}

int64_t met_median_low(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t ordered[MAX_MEMBERS];
    for (int index = 0; index < count; index++) {
        int64_t value = values[index];
        int slot = index;
        while (slot > 0 && ordered[slot - 1] > value) {
            ordered[slot] = ordered[slot - 1];
            slot--;
        }
        ordered[slot] = value;
    }
    return ordered[(count - 1) / 2];
}

int64_t met_spread(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int index = 0; index < count; index++) {
        total += values[index];
    }
    int64_t mean = total / (int64_t)count;
    int64_t squares = 0;
    for (int index = 0; index < count; index++) {
        int64_t delta = values[index] - mean;
        squares += delta * delta;
    }
    return met_isqrt(squares / (int64_t)count);
}

int64_t met_balance_bp(int64_t lowest, int64_t highest) {
    if (highest <= 0) {
        return 0;
    }
    return (lowest * 1000) / highest;
}

void met_report_line(const Registry *reg, char *out, size_t out_size) {
    int count = reg_size(reg);
    int64_t atk_total = 0;
    int64_t def_total = 0;
    int64_t sup_total = 0;
    reg_column_sums(reg, &atk_total, &def_total, &sup_total);
    if (count == 0) {
        snprintf(out, out_size,
                 "REPORT count=0 atk_mean=0 def_mean=0 sup_mean=0 atk_median=0 "
                 "sd_total=0 balance=0 top=-");
        return;
    }
    int64_t atk_values[MAX_MEMBERS];
    int64_t totals[MAX_MEMBERS];
    const char *top = "-";
    int64_t top_total = -1;
    for (int index = 0; index < count; index++) {
        const Member *member = reg_at(reg, index);
        atk_values[index] = member->atk;
        totals[index] = member->atk + member->def + member->sup;
        if (totals[index] > top_total) {
            top_total = totals[index];
            top = member->ident;
        }
    }
    int64_t atk_mean = atk_total / (int64_t)count;
    int64_t def_mean = def_total / (int64_t)count;
    int64_t sup_mean = sup_total / (int64_t)count;
    int64_t atk_median = met_median_low(atk_values, count);
    int64_t sd_total = met_spread(totals, count);
    int64_t lowest = atk_total;
    if (def_total < lowest) {
        lowest = def_total;
    }
    if (sup_total < lowest) {
        lowest = sup_total;
    }
    int64_t highest = atk_total;
    if (def_total > highest) {
        highest = def_total;
    }
    if (sup_total > highest) {
        highest = sup_total;
    }
    int64_t balance = met_balance_bp(lowest, highest);
    snprintf(out, out_size,
             "REPORT count=%d atk_mean=%" PRId64 " def_mean=%" PRId64
             " sup_mean=%" PRId64 " atk_median=%" PRId64 " sd_total=%" PRId64
             " balance=%" PRId64 " top=%s",
             count, atk_mean, def_mean, sup_mean, atk_median, sd_total, balance, top);
}

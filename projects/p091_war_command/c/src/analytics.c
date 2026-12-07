#include "app.h"

static int compare_power(const void *left_ptr, const void *right_ptr)
{
    long long left = *(const long long *)left_ptr;
    long long right = *(const long long *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static long long power_sum(const State *state)
{
    long long total = 0;
    for (int i = 0; i < state->unit_count; i += 1) {
        total += unit_power(&state->units[i]);
    }
    return total;
}

static long long median_power(const State *state)
{
    long long powers[MAX_UNITS];
    int count = 0;
    for (int i = 0; i < state->unit_count; i += 1) {
        powers[count] = unit_power(&state->units[i]);
        count += 1;
    }
    if (count == 0) {
        return 0;
    }
    qsort(powers, (size_t)count, sizeof(powers[0]), compare_power);
    int middle = count / 2;
    if (count % 2 == 1) {
        return powers[middle];
    }
    return (powers[middle - 1] + powers[middle]) / 2;
}

void stats_report(const State *state, OutBuf *out)
{
    if (!state->inited) {
        out_emit(out, err_line("NOT_INIT"));
        return;
    }
    const Unit *best = query_strongest(state, 0, "");
    const char *top_id = best == NULL ? "-" : best->id;
    out_format(out, "UNITS %d", state->unit_count);
    out_format(out, "GOLD %lld", state->gold);
    out_format(out, "SUPPLY %lld %lld", supply_used(state), state->cap);
    out_format(out, "TERR %lld %d", owned_count(state), state->terr_count);
    out_format(out, "POWER %lld", power_sum(state));
    out_format(out, "TOP %s", top_id);
    out_format(out, "MEDIAN %lld", median_power(state));
}

#include "app.h"

long long median_income(const long long *incomes, int count) {
    if (count <= 0) {
        return 0;
    }
    long long ordered[MAX_STRUCTURES];
    int size = count;
    if (size > MAX_STRUCTURES) {
        size = MAX_STRUCTURES;
    }
    for (int index = 0; index < size; index += 1) {
        ordered[index] = incomes[index];
    }
    for (int index = 1; index < size; index += 1) {
        long long key = ordered[index];
        int position = index - 1;
        while (position >= 0 && ordered[position] > key) {
            ordered[position + 1] = ordered[position];
            position -= 1;
        }
        ordered[position + 1] = key;
    }
    return ordered[(size - 1) / 2];
}

int collect_incomes(const State *state, long long *values_out) {
    int count = 0;
    for (int index = 0; index < state->count; index += 1) {
        values_out[count] = state->items[index].income;
        count += 1;
    }
    return count;
}

void summarize_state(const State *state, char *out) {
    long long total_income = 0;
    long long total_build_cost = 0;
    long long maximum = 0;
    long long minimum = 0;
    for (int index = 0; index < state->count; index += 1) {
        const Structure *structure = &state->items[index];
        total_income += structure->income;
        total_build_cost += total_cost(structure);
        if (index == 0) {
            maximum = structure->income;
            minimum = structure->income;
        } else if (maximum < structure->income) {
            maximum = structure->income;
        } else if (minimum > structure->income) {
            minimum = structure->income;
        }
    }
    long long mean = 0;
    if (state->count > 0) {
        mean = total_income / state->count;
    }
    long long incomes[MAX_STRUCTURES];
    int income_count = collect_incomes(state, incomes);
    long long median = median_income(incomes, income_count);
    long long outliers = 0;
    for (int index = 0; index < state->count; index += 1) {
        if (state->items[index].income > mean * 2) {
            outliers += 1;
        }
    }
    long long upkeep = state->army / 2;
    if (upkeep > 500000) {
        upkeep = 500000;
    }
    snprintf(out, OUT_MAX,
             "STATS %d %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld",
             state->count, total_income, mean, median, maximum, minimum,
             total_build_cost, state->army, upkeep, state->wins,
             state->turn, outliers);
}

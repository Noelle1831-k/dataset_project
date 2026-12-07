#include "app.h"

static int compare_int(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

static long long mean_attack(GameState *state) {
    long long total = 0;
    int count = 0;
    for (int i = 0; i < state->unit_count; ++i) {
        if (unit_is_active(&state->units[i])) {
            total += state->units[i].attack;
            count += 1;
        }
    }
    if (count == 0) {
        return 0;
    }
    return total / count;
}

static int lower_median_defense(GameState *state) {
    int values[MAX_UNITS];
    int count = 0;
    for (int i = 0; i < state->unit_count; ++i) {
        if (unit_is_active(&state->units[i])) {
            values[count] = state->units[i].defense;
            count += 1;
        }
    }
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int), compare_int);
    return values[(count - 1) / 2];
}

void run_stats(GameState *state, int argc, char *args[], char *out, size_t cap) {
    (void)args;
    if (argc != 0) {
        app_fail(out, "E_ARGS");
        return;
    }
    if (!state->initialized) {
        app_fail(out, "E_STATE");
        return;
    }
    int active = 0;
    long long troops = 0;
    long long best_power = 0;
    const char *best_id = "-";
    for (int i = 0; i < state->unit_count; ++i) {
        Unit *unit = &state->units[i];
        if (!unit_is_active(unit)) {
            continue;
        }
        active += 1;
        troops += unit->troops;
        long long power = unit_power(unit);
        bool tie_break = strcmp(best_id, "-") == 0 || strcmp(unit->id, best_id) < 0;
        if (power > best_power || (power == best_power && tie_break)) {
            best_id = unit->id;
            best_power = power;
        }
    }
    size_t used = 0;
    out[0] = '\0';
    append_str(out, cap, &used, "STATS ");
    append_int(out, cap, &used, state->turn);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, state->unit_count);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, active);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, troops);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, state->gold);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, state->supply);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, state->morale);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, state->battles);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, state->wins);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, state->losses);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, mean_attack(state));
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, lower_median_defense(state));
    append_str(out, cap, &used, " ");
    append_str(out, cap, &used, best_id);
    append_str(out, cap, &used, " ");
    append_int(out, cap, &used, best_power);
}

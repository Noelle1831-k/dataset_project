#include "app.h"

int average_values(const int *values, int count) {
    int total = 0;
    int i = 0;
    while (i < count) {
        total += values[i];
        i += 1;
    }
    if (count == 0) {
        return 0;
    }
    return total / count;
}

void stats_line(const State *state, char *output, size_t output_size) {
    int skills[MAX_EMPLOYEES];
    int moods[MAX_EMPLOYEES];
    int prods[MAX_EMPLOYEES];
    const char *roles[4] = {"DEV", "HR", "OPS", "SALES"};
    int totals[4] = {0, 0, 0, 0};
    int present[4] = {0, 0, 0, 0};
    int i = 0;
    while (i < state->count) {
        const Employee *employee = &state->employees[i];
        skills[i] = employee->skill;
        moods[i] = employee->morale;
        int score = productivity(employee);
        prods[i] = score;
        int r = 0;
        while (r < 4) {
            if (strcmp(employee->role, roles[r]) == 0) {
                totals[r] += score;
                present[r] = 1;
                break;
            }
            r += 1;
        }
        i += 1;
    }
    const char *best_role = "-";
    int best_total = -1;
    for (int r = 0; r < 4; r += 1) {
        if (present[r] && totals[r] > best_total) {
            best_total = totals[r];
            best_role = roles[r];
        }
    }
    int prod_total = 0;
    for (int j = 0; j < state->count; j += 1) {
        prod_total += prods[j];
    }
    snprintf(output, output_size,
             "OK STATS count=%d avg_skill=%d avg_morale=%d payroll=%d "
             "avg_prod=%d total_prod=%d top_role=%s",
             state->count, average_values(skills, state->count),
             average_values(moods, state->count), payroll_total(state),
             average_values(prods, state->count), prod_total, best_role);
}

void state_line(const State *state, char *output, size_t output_size) {
    snprintf(output, output_size, "OK STATE count=%d capacity=%d budget=%d week=%d",
             state->count, state->capacity, state->budget, state->week);
}

void filter_line(const Employee *found, int count, char *output, size_t output_size) {
    size_t used = (size_t)snprintf(output, output_size, "OK FILTER %d", count);
    int i = 0;
    while (i < count) {
        int written = snprintf(output + used, output_size - used, " %s", found[i].eid);
        if (written < 0) {
            break;
        }
        used += (size_t)written;
        if (used >= output_size) {
            break;
        }
        i += 1;
    }
}

void tick_line(const State *state, int payroll, char *output, size_t output_size) {
    int prods[MAX_EMPLOYEES];
    int i = 0;
    while (i < state->count) {
        prods[i] = productivity(&state->employees[i]);
        i += 1;
    }
    snprintf(output, output_size, "OK TICK week=%d payroll=%d budget=%d avg_prod=%d",
             state->week, payroll, state->budget,
             average_values(prods, state->count));
}

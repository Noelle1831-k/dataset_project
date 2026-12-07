#include "app.h"

int productivity(const Employee *employee) {
    int base = (employee->skill * employee->morale) / 100;
    int bonus = task_bonus(employee->task);
    int difference = employee->hours - 40;
    if (difference < 0) {
        difference = -difference;
    }
    int drift = difference / 10;
    return clamp_int(base + bonus - drift, 0, 120);
}

static int compare_ranked(const void *left, const void *right) {
    const Employee *a = (const Employee *)left;
    const Employee *b = (const Employee *)right;
    int left_score = productivity(a);
    int right_score = productivity(b);
    if (left_score != right_score) {
        return right_score - left_score;
    }
    return strcmp(a->eid, b->eid);
}

int rank_employees(const State *state, Employee *output) {
    int i = 0;
    while (i < state->count) {
        output[i] = state->employees[i];
        i += 1;
    }
    qsort(output, (size_t)state->count, sizeof(Employee), compare_ranked);
    return state->count;
}

void top_line(const State *state, int count, char *output, size_t output_size) {
    Employee ordered[MAX_EMPLOYEES];
    int total = rank_employees(state, ordered);
    if (count > total) {
        count = total;
    }
    size_t used = (size_t)snprintf(output, output_size, "OK TOP %d", count);
    int i = 0;
    while (i < count) {
        int written = snprintf(output + used, output_size - used, " %s:%d",
                               ordered[i].eid, productivity(&ordered[i]));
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

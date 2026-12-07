#include "app.h"

static void sort_values(int *values, int count) {
    int i = 0;
    int j = 0;
    for (i = 1; i < count; i++) {
        int key = values[i];
        j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j--;
        }
        values[j + 1] = key;
    }
}

int median_value(const int *values, int count) {
    int ordered[MAX_EMPLOYEES];
    int middle = 0;
    int i = 0;
    if (count <= 0) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        ordered[i] = values[i];
    }
    sort_values(ordered, count);
    middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

void analyze(State *st, Stats *out) {
    int skill_sum = 0;
    int perf_sum = 0;
    int completed_sum = 0;
    int training_sum = 0;
    int best = 0;
    int skills[MAX_EMPLOYEES];
    int i = 0;
    for (i = 0; i < st->emp_count; i++) {
        Employee *emp = &st->employees[i];
        int score = efficiency(emp);
        skill_sum += emp->skill;
        perf_sum += emp->perf;
        completed_sum += emp->completed;
        training_sum += emp->trainings;
        skills[i] = emp->skill;
        if (score > best) {
            best = score;
        }
    }
    out->count = st->emp_count;
    out->budget = st->budget;
    out->capacity = st->capacity;
    out->step = st->step;
    out->avg_skill = 0;
    out->avg_perf = 0;
    if (out->count > 0) {
        out->avg_skill = skill_sum / out->count;
        out->avg_perf = perf_sum / out->count;
    }
    out->median_skill = median_value(skills, out->count);
    out->wage = total_wage(st);
    out->active = active_tasks(st);
    out->completed = completed_sum;
    out->trainings = training_sum;
    out->best = best;
}

void stats_line(State *st, char *buffer, size_t size) {
    Stats data;
    analyze(st, &data);
    snprintf(buffer, size, "OK STATS %d %d %d %d %d %d %d %d %d %d %d %d",
             data.count, data.budget, data.capacity, data.step,
             data.avg_skill, data.avg_perf, data.median_skill, data.wage,
             data.active, data.completed, data.trainings, data.best);
}

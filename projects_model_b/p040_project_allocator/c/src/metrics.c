#include "common.h"

int64_t met_mean(const int64_t *values, int count) {
    int64_t total = 0;
    if (count <= 0) {
        return 0;
    }
    for (int i = 0; i < count; i++) {
        total += values[i];
    }
    return total / count;
}

static void sort_values(int64_t *values, int count) {
    for (int i = 1; i < count; i++) {
        int64_t key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j--;
        }
        values[j + 1] = key;
    }
}

int64_t met_median(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t copy[PA_MAX_TASKS];
    memcpy(copy, values, sizeof(int64_t) * (size_t)count);
    sort_values(copy, count);
    int middle = count / 2;
    if (count % 2 == 1) {
        return copy[middle];
    }
    return (copy[middle - 1] + copy[middle]) / 2;
}

int64_t met_percentile(const int64_t *values, int count, int64_t percent) {
    if (count <= 0) {
        return 0;
    }
    int64_t copy[PA_MAX_TASKS];
    memcpy(copy, values, sizeof(int64_t) * (size_t)count);
    sort_values(copy, count);
    int index = (int)(((int64_t)(count - 1) * percent) / 100);
    return copy[index];
}

int64_t met_outliers(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t threshold = met_mean(values, count) * 2;
    int64_t total = 0;
    for (int i = 0; i < count; i++) {
        if (values[i] > threshold) {
            total++;
        }
    }
    return total;
}

void met_report(const State *state) {
    int64_t efforts[PA_MAX_TASKS];
    int64_t remainings[PA_MAX_TASKS];
    int64_t priorities[PA_MAX_TASKS];
    int64_t total = state->task_count;
    int64_t done = 0;
    int64_t late = 0;
    int64_t blocked = 0;
    int64_t skill_total = 0;
    int64_t used = 0;
    for (int i = 0; i < state->task_count; i++) {
        const Task *task = &state->tasks[i];
        const char *status = dom_task_status(state, task);
        efforts[i] = task->effort;
        remainings[i] = task->remaining;
        priorities[i] = task->priority;
        if (strcmp(status, "done") == 0) {
            done++;
        }
        if (!task->done && state->project.elapsed >= state->project.deadline) {
            late++;
        }
        if (!task->done && task->dep[0] != '\0') {
            Task *dep = reg_task((State *)state, task->dep);
            if (dep == NULL || !dep->done) {
                blocked++;
            }
        }
    }
    for (int i = 0; i < state->role_count; i++) {
        skill_total += state->roles[i].skill;
        used += state->roles[i].worked;
    }
    int64_t capacity = skill_total * state->project.elapsed;
    int64_t completion = total > 0 ? done * 10000 / total : 0;
    int64_t utilization = capacity > 0 ? used * 10000 / capacity : 0;
    int64_t budget_bp = (state->project.budget - state->project.spent > 0
                             ? state->project.budget - state->project.spent
                             : 0) * 10000 / state->project.budget;
    int64_t overrun = state->project.elapsed > state->project.deadline
                          ? state->project.elapsed - state->project.deadline
                          : 0;
    int64_t deadline_bp = 10000 - overrun * 1000;
    if (deadline_bp < 0) {
        deadline_bp = 0;
    }
    int64_t final_score = (4500 * completion + 2500 * utilization +
                           2000 * budget_bp + 1000 * deadline_bp) / 10000;
    const char *rating = "D";
    if (final_score >= 9000) {
        rating = "S";
    } else if (final_score >= 8000) {
        rating = "A";
    } else if (final_score >= 7000) {
        rating = "B";
    } else if (final_score >= 6000) {
        rating = "C";
    }
    printf("OK REPORT tasks=%lld done=%lld late=%lld blocked=%lld\n",
           (long long)total, (long long)done, (long long)late,
           (long long)blocked);
    printf("WORK capacity=%lld used=%lld utilization_bp=%lld\n",
           (long long)capacity, (long long)used, (long long)utilization);
    printf("FIN budget=%lld spent=%lld budget_bp=%lld deadline=%lld elapsed=%lld "
           "deadline_bp=%lld\n", (long long)state->project.budget,
           (long long)state->project.spent, (long long)budget_bp,
           (long long)state->project.deadline, (long long)state->project.elapsed,
           (long long)deadline_bp);
    printf("SCORE completion_bp=%lld final=%lld rating=%s\n",
           (long long)completion, (long long)final_score, rating);
    printf("STATS mean_effort=%lld median_remaining=%lld p90_priority=%lld "
           "outliers=%lld\n", (long long)met_mean(efforts, (int)total),
           (long long)met_median(remainings, (int)total),
           (long long)met_percentile(priorities, (int)total, 90),
           (long long)met_outliers(efforts, (int)total));
    for (int i = 0; i < state->role_count; i++) {
        printf("ROLE name=%s skill=%lld rate=%lld worked=%lld\n",
               state->roles[i].name, (long long)state->roles[i].skill,
               (long long)state->roles[i].rate,
               (long long)state->roles[i].worked);
    }
    printf("END\n");
}

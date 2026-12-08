#include "common.h"

static int compare_filter(const void *left, const void *right) {
    const Task *a = left;
    const Task *b = right;
    if (a->start != b->start) return a->start < b->start ? -1 : 1;
    if (a->priority != b->priority) return a->priority > b->priority ? -1 : 1;
    if (a->duration != b->duration) return a->duration > b->duration ? -1 : 1;
    if (a->task_id != b->task_id) return a->task_id < b->task_id ? -1 : 1;
    return 0;
}

static int compare_rank(const void *left, const void *right) {
    const Task *a = left;
    const Task *b = right;
    int64_t score_a = dom_score(a);
    int64_t score_b = dom_score(b);
    if (score_a != score_b) return score_a > score_b ? -1 : 1;
    if (a->priority != b->priority) return a->priority > b->priority ? -1 : 1;
    if (a->duration != b->duration) return a->duration > b->duration ? -1 : 1;
    if (a->start != b->start) return a->start < b->start ? -1 : 1;
    if (a->task_id != b->task_id) return a->task_id < b->task_id ? -1 : 1;
    return 0;
}

int64_t srch_filter(const Task *tasks, int64_t count, int64_t from, int64_t to,
                    int64_t min_priority, Task **out) {
    *out = NULL;
    if (count <= 0) {
        return 0;
    }
    Task *selected = malloc((size_t)count * sizeof(Task));
    if (selected == NULL) {
        return 0;
    }
    int64_t used = 0;
    for (int64_t index = 0; index < count; ++index) {
        if (tasks[index].start >= to || dom_finish(&tasks[index]) <= from) {
            continue;
        }
        if (tasks[index].priority < min_priority) {
            continue;
        }
        selected[used] = tasks[index];
        used += 1;
    }
    if (used == 0) {
        free(selected);
        return 0;
    }
    qsort(selected, (size_t)used, sizeof(Task), compare_filter);
    *out = selected;
    return used;
}

int64_t srch_leaderboard(const Task *tasks, int64_t count, int64_t limit,
                         Task **out) {
    *out = NULL;
    if (count <= 0 || limit == 0) {
        return 0;
    }
    Task *ranked = malloc((size_t)count * sizeof(Task));
    if (ranked == NULL) {
        return 0;
    }
    memcpy(ranked, tasks, (size_t)count * sizeof(Task));
    qsort(ranked, (size_t)count, sizeof(Task), compare_rank);
    int64_t wanted = count < limit ? count : limit;
    *out = ranked;
    return wanted;
}

bool srch_best(const Task *tasks, int64_t count, Task *out) {
    if (count <= 0) {
        return false;
    }
    Task *ranked = NULL;
    if (srch_leaderboard(tasks, count, 1, &ranked) == 0) {
        return false;
    }
    *out = ranked[0];
    free(ranked);
    return true;
}

void srch_print_filter(const Task *tasks, int64_t count) {
    printf("RESULT %" PRId64 "\n", count);
    for (int64_t index = 0; index < count; ++index) {
        printf("TASK %" PRId64 " %s %" PRId64 " %" PRId64 " %" PRId64 "\n",
               tasks[index].task_id, tasks[index].name, tasks[index].start,
               tasks[index].duration, tasks[index].priority);
    }
}

void srch_print_leaderboard(const Task *tasks, int64_t count) {
    printf("LEADERBOARD %" PRId64 "\n", count);
    for (int64_t index = 0; index < count; ++index) {
        printf("RANK %" PRId64 " %" PRId64 " %s %" PRId64 "\n", index + 1,
               tasks[index].task_id, tasks[index].name, dom_score(&tasks[index]));
    }
}

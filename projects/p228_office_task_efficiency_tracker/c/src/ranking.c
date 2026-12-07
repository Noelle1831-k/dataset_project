#include "app.h"

int score_of(const Task *task)
{
    int denom = task->estimate * 2;
    if (task->spent > 0) {
        denom = task->spent;
    }
    if (denom <= 0) {
        return 0;
    }
    int raw = (task->estimate * SCORE_SCALE) / denom;
    if (raw > SCORE_SCALE) {
        raw = SCORE_SCALE;
    }
    if (task_finished(task) && task_overdue(task)) {
        raw -= (task->done_day - task->deadline) * LATE_PENALTY;
    }
    if (raw < 0) {
        raw = 0;
    }
    return raw;
}

int rank_compare(const void *left, const void *right)
{
    const Task *a = (const Task *)left;
    const Task *b = (const Task *)right;
    int left_score = score_of(a);
    int right_score = score_of(b);
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    return strcmp(a->tid, b->tid);
}

int rank_tasks(Task *tasks, int count, int limit, Task *picked)
{
    qsort(tasks, (size_t)count, sizeof(Task), rank_compare);
    int kept = count;
    if (limit < kept) {
        kept = limit;
    }
    int i = 0;
    while (i < kept) {
        picked[i] = tasks[i];
        i += 1;
    }
    return kept;
}

void run_rank(Store *store, char args[MAX_TOKENS][MAX_TOKEN + 1], int argc,
              Outcome *out)
{
    if (argc != 1) {
        outcome_err(out, "ARG");
        return;
    }
    int limit = 0;
    if (!parse_positive(args[0], &limit) || limit > MAX_RANK) {
        outcome_err(out, "ARG");
        return;
    }
    Task ordered[MAX_TASKS];
    int i = 0;
    while (i < store->count) {
        ordered[i] = store->tasks[i];
        i += 1;
    }
    Task picked[MAX_TASKS];
    int kept = rank_tasks(ordered, store->count, limit, picked);
    char line[MAX_LINE_LEN];
    snprintf(line, sizeof(line), "RANK %d", kept);
    outcome_ok(out, line);
    int pos = 0;
    while (pos < kept) {
        snprintf(line, sizeof(line), "R %d %s %d",
                 pos + 1, picked[pos].tid, score_of(&picked[pos]));
        outcome_add(out, line);
        pos += 1;
    }
    outcome_add(out, "END");
}

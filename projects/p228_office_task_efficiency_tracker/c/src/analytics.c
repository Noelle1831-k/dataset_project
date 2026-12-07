#include "app.h"

int mean_score(const int *scores, int count)
{
    if (count <= 0) {
        return 0;
    }
    int total = 0;
    int i = 0;
    while (i < count) {
        total += scores[i];
        i += 1;
    }
    return total / count;
}

int median_score(int *scores, int count)
{
    if (count <= 0) {
        return 0;
    }
    int i = 1;
    while (i < count) {
        int value = scores[i];
        int pos = i - 1;
        while (pos >= 0 && scores[pos] > value) {
            scores[pos + 1] = scores[pos];
            pos -= 1;
        }
        scores[pos + 1] = value;
        i += 1;
    }
    int mid = count / 2;
    if (count % 2 == 1) {
        return scores[mid];
    }
    return (scores[mid - 1] + scores[mid]) / 2;
}

void score_extremes(const int *scores, int count, int *high, int *low)
{
    *high = 0;
    *low = 0;
    if (count <= 0) {
        return;
    }
    *high = scores[0];
    *low = scores[0];
    int i = 1;
    while (i < count) {
        if (scores[i] > *high) {
            *high = scores[i];
        }
        if (scores[i] < *low) {
            *low = scores[i];
        }
        i += 1;
    }
}

int due_candidates(Store *store, int day, Task *picked)
{
    int count = 0;
    int i = 0;
    while (i < store->count) {
        const Task *task = &store->tasks[i];
        if (task_finished(task)) {
            i += 1;
            continue;
        }
        if (task->deadline > day) {
            i += 1;
            continue;
        }
        picked[count] = *task;
        count += 1;
        i += 1;
    }
    return count;
}

int plan_compare(const void *left, const void *right)
{
    const Task *a = (const Task *)left;
    const Task *b = (const Task *)right;
    if (a->deadline != b->deadline) {
        return a->deadline < b->deadline ? -1 : 1;
    }
    if (a->estimate != b->estimate) {
        return a->estimate < b->estimate ? -1 : 1;
    }
    return strcmp(a->tid, b->tid);
}

void run_stats(Store *store, char args[MAX_TOKENS][MAX_TOKEN + 1], int argc,
               Outcome *out)
{
    (void)args;
    if (argc != 0) {
        outcome_err(out, "ARG");
        return;
    }
    int open_count = 0;
    int active_count = 0;
    int done_count = 0;
    store_status_counts(store, &open_count, &active_count, &done_count);
    int scores[MAX_TASKS];
    int count = 0;
    int spent_total = 0;
    int estimate_total = 0;
    int late_count = 0;
    int i = 0;
    while (i < store->count) {
        const Task *task = &store->tasks[i];
        scores[count] = score_of(task);
        count += 1;
        spent_total += task->spent;
        estimate_total += task->estimate;
        if (task_overdue(task)) {
            late_count += 1;
        }
        i += 1;
    }
    int high = 0;
    int low = 0;
    int avg = mean_score(scores, count);
    int median = median_score(scores, count);
    score_extremes(scores, count, &high, &low);
    char line[MAX_LINE_LEN];
    snprintf(line, sizeof(line),
             "STATS total=%d done=%d active=%d open=%d",
             store_size(store), done_count, active_count, open_count);
    outcome_ok(out, line);
    snprintf(line, sizeof(line), "TIME spent=%d est=%d",
             spent_total, estimate_total);
    outcome_add(out, line);
    snprintf(line, sizeof(line), "EFF avg=%d median=%d max=%d min=%d",
             avg, median, high, low);
    outcome_add(out, line);
    snprintf(line, sizeof(line), "LATE count=%d", late_count);
    outcome_add(out, line);
}

void run_plan(Store *store, char args[MAX_TOKENS][MAX_TOKEN + 1], int argc,
              Outcome *out)
{
    if (argc != 2) {
        outcome_err(out, "ARG");
        return;
    }
    int day = 0;
    int budget = 0;
    if (!parse_nonneg(args[0], &day) || !parse_nonneg(args[1], &budget)) {
        outcome_err(out, "ARG");
        return;
    }
    if (budget > MAX_BUDGET) {
        outcome_err(out, "ARG");
        return;
    }
    Task candidates[MAX_TASKS];
    int count = due_candidates(store, day, candidates);
    qsort(candidates, (size_t)count, sizeof(Task), plan_compare);
    Task chosen[MAX_TASKS];
    int chosen_count = 0;
    int used = 0;
    int skipped = 0;
    int i = 0;
    while (i < count) {
        const Task *task = &candidates[i];
        if (used + task->estimate > budget) {
            skipped += 1;
            i += 1;
            continue;
        }
        used += task->estimate;
        chosen[chosen_count] = *task;
        chosen_count += 1;
        i += 1;
    }
    char line[MAX_LINE_LEN];
    snprintf(line, sizeof(line),
             "PLAN day=%d budget=%d chosen=%d used=%d skipped=%d",
             day, budget, chosen_count, used, skipped);
    outcome_ok(out, line);
    int cum = 0;
    int pos = 0;
    while (pos < chosen_count) {
        cum += chosen[pos].estimate;
        snprintf(line, sizeof(line), "P %d %s %d %d %d",
                 pos + 1, chosen[pos].tid, chosen[pos].deadline,
                 chosen[pos].estimate, cum);
        outcome_add(out, line);
        pos += 1;
    }
    outcome_add(out, "END");
}

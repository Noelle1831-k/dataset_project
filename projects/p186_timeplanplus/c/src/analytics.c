#include "app.h"

int median_int(const int *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int copy[MAX_TASKS];
    const int size = count < MAX_TASKS ? count : MAX_TASKS;
    for (int index = 0; index < size; index += 1) {
        copy[index] = values[index];
    }
    for (int index = 1; index < size; index += 1) {
        const int key = copy[index];
        int probe = index - 1;
        while (probe >= 0 && copy[probe] > key) {
            copy[probe + 1] = copy[probe];
            probe -= 1;
        }
        copy[probe + 1] = key;
    }
    const int mid = size / 2;
    if (size % 2 == 1) {
        return copy[mid];
    }
    return (copy[mid - 1] + copy[mid]) / 2;
}

void format_stats(const AppState *state, char *out, size_t cap) {
    Totals totals;
    compute_totals(state, &totals);
    int pct = 0;
    if (totals.total_dur > 0) {
        pct = totals.total_done * 100 / totals.total_dur;
    }
    int avg = 0;
    if (totals.count > 0) {
        avg = totals.total_done / totals.count;
    }
    const int median = median_int(totals.durations, totals.count);
    snprintf(out, cap, "STATS %d %d %d %d %d %d %d %d %d %d %d",
             totals.count, totals.done, totals.open, totals.total_dur,
             totals.total_done, pct, avg, median, totals.habits,
             totals.habit_sum, totals.best_streak);
}

void format_plan(const AppState *state, int budget, char *out, size_t cap) {
    static Row rows[MAX_TASKS];
    static PlanResult result;
    const int count = open_candidates(state, rows, MAX_TASKS);
    sort_for_plan(rows, count);
    pick_within(rows, count, budget, &result);
    int pos = snprintf(out, cap, "PLAN %d %d %d", result.placed_len,
                       result.used, budget - result.used);
    for (int index = 0; index < result.placed_len && pos < (int)cap; index += 1) {
        const Placed *placed = &result.placed[index];
        pos += snprintf(out + pos, cap - (size_t)pos, "\nT %s %d %d",
                        placed->id, placed->cursor, placed->left);
    }
    for (int index = 0; index < result.skipped_len && pos < (int)cap; index += 1) {
        pos += snprintf(out + pos, cap - (size_t)pos, "\nS %s %d",
                        result.skipped[index].id, result.skipped[index].left);
    }
}

void format_top(const AppState *state, int limit, char *out, size_t cap) {
    static Row rows[MAX_TASKS];
    const int total = collect_tasks(state, "", rows, MAX_TASKS);
    rank_tasks(rows, total);
    const int shown = total < limit ? total : limit;
    int pos = snprintf(out, cap, "TOP %d", shown);
    for (int index = 0; index < shown && pos < (int)cap; index += 1) {
        const Task *task = &rows[index].task;
        const int pct = task->done * 100 / task->dur;
        pos += snprintf(out + pos, cap - (size_t)pos, "\n%d %s %d %d %d %d",
                        index + 1, rows[index].id, task->prio, task->done,
                        task->dur, pct);
    }
}

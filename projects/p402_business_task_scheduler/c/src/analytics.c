#include "app.h"

void stats(Store *state, char **tokens, int count) {
    if (count != 2) {
        emit_error("SYNTAX");
        return;
    }
    int now = 0;
    const char *error = parse_domain(tokens[1], 0, 1000000, &now);
    if (error != NULL) {
        emit_error(error);
        return;
    }
    int total = 0;
    int open_count = 0;
    int active_count = 0;
    int done_count = 0;
    int overdue = 0;
    int progress_sum = 0;
    static int deadlines[MAX_TASKS];
    for (int index = 0; index < state->count; index++) {
        const Task *task = &state->tasks[index];
        total++;
        progress_sum += task->progress;
        deadlines[total - 1] = task->deadline;
        const char *status = status_of(task);
        if (strcmp(status, "OPEN") == 0) {
            open_count++;
        } else if (strcmp(status, "ACTIVE") == 0) {
            active_count++;
        } else {
            done_count++;
        }
        if (strcmp(status, "DONE") != 0 && task->deadline < now) {
            overdue++;
        }
    }
    int average = 0;
    int median = 0;
    if (total > 0) {
        average = progress_sum / total;
        for (int position = 1; position < total; position++) {
            int key = deadlines[position];
            int cursor = position - 1;
            while (cursor >= 0 && deadlines[cursor] > key) {
                deadlines[cursor + 1] = deadlines[cursor];
                cursor--;
            }
            deadlines[cursor + 1] = key;
        }
        median = deadlines[(total - 1) / 2];
    }
    printf("STATS tasks=%d open=%d active=%d done=%d overdue=%d avg_progress=%d median_deadline=%d\n", total, open_count, active_count, done_count, overdue, average, median);
}

void sched(Store *state, char **tokens, int count) {
    if (count != 3) {
        emit_error("SYNTAX");
        return;
    }
    if (!is_word(tokens[1], TITLE_LIMIT)) {
        emit_error("ARG");
        return;
    }
    int capacity = 0;
    const char *error = parse_domain(tokens[2], 1, 100000, &capacity);
    if (error != NULL) {
        emit_error(error);
        return;
    }
    static Task pool[MAX_TASKS];
    static Task picked[MAX_TASKS];
    static Task skipped[MAX_TASKS];
    int total = collect_candidates(state, tokens[1], pool);
    qsort(pool, (size_t)total, sizeof(Task), compare_tasks);
    int used = 0;
    int picked_count = 0;
    int skipped_count = 0;
    for (int index = 0; index < total; index++) {
        if (used + pool[index].effort <= capacity) {
            used += pool[index].effort;
            picked[picked_count] = pool[index];
            picked_count++;
        } else {
            skipped[skipped_count] = pool[index];
            skipped_count++;
        }
    }
    printf("SCHED %s %d %d\n", tokens[1], used, skipped_count);
    for (int index = 0; index < picked_count; index++) {
        printf("S %d %d\n", picked[index].id, picked[index].effort);
    }
    for (int index = 0; index < skipped_count; index++) {
        printf("X %d\n", skipped[index].id);
    }
}

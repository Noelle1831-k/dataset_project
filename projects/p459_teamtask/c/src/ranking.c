#include "app.h"

static int compare_rank(const void *left, const void *right) {
    Task *a = *(Task * const *)left;
    Task *b = *(Task * const *)right;
    if (a->priority != b->priority) {
        if (a->priority > b->priority) {
            return -1;
        }
        return 1;
    }
    if (a->deadline != b->deadline) {
        if (a->deadline < b->deadline) {
            return -1;
        }
        return 1;
    }
    return strcmp(a->id, b->id);
}

void cmd_rank(Store *store, char **args, int argc, char *out) {
    Task *rows[MAX_TASKS];
    int limit = 0;
    int total = 0;
    int index = 0;
    int i;
    if (argc != 1) {
        copy_text(out, OUT_MAX, "ERR ARG");
        return;
    }
    if (!parse_int(args[0], &limit)) {
        copy_text(out, OUT_MAX, "ERR ARG");
        return;
    }
    if (!in_range(limit, 0, 100000)) {
        copy_text(out, OUT_MAX, "ERR RANGE");
        return;
    }
    for (i = 0; i < store->task_count; i += 1) {
        rows[total] = &store->tasks[i];
        total += 1;
    }
    qsort(rows, (size_t)total, sizeof(Task *), compare_rank);
    copy_text(out, OUT_MAX, "");
    while (index < total && index < limit) {
        Task *task = rows[index];
        if (index > 0) {
            append_text(out, OUT_MAX, "\n");
        }
        append_text(out, OUT_MAX, "RANK ");
        append_text(out, OUT_MAX, task->id);
        append_text(out, OUT_MAX, " ");
        append_int(out, OUT_MAX, task->priority);
        append_text(out, OUT_MAX, " ");
        append_int(out, OUT_MAX, task->deadline);
        append_text(out, OUT_MAX, " ");
        append_int(out, OUT_MAX, progress_of(task));
        index += 1;
    }
    if (index > 0) {
        append_text(out, OUT_MAX, "\n");
    }
    append_text(out, OUT_MAX, "END ");
    append_int(out, OUT_MAX, index);
}

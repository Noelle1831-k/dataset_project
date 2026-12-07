#include "app.h"

void cmd_stats(Store *store, char **args, int argc, char *out) {
    (void)args;
    int open_count = 0;
    int done_count = 0;
    int estimate_sum = 0;
    int logged_sum = 0;
    int progress_sum = 0;
    int overdue = 0;
    int average = 0;
    int i;
    if (argc != 0) {
        copy_text(out, OUT_MAX, "ERR ARG");
        return;
    }
    for (i = 0; i < store->task_count; i += 1) {
        Task *task = &store->tasks[i];
        if (strcmp(task->status, "DONE") == 0) {
            done_count += 1;
        } else {
            open_count += 1;
            if (task->deadline < store->now) {
                overdue += 1;
            }
        }
        estimate_sum += task->estimate;
        logged_sum += task->logged;
        progress_sum += progress_of(task);
    }
    if (store->task_count > 0) {
        average = progress_sum / store->task_count;
    }
    copy_text(out, OUT_MAX, "STATS tasks=");
    append_int(out, OUT_MAX, store->task_count);
    append_text(out, OUT_MAX, " members=");
    append_int(out, OUT_MAX, store->member_count);
    append_text(out, OUT_MAX, " open=");
    append_int(out, OUT_MAX, open_count);
    append_text(out, OUT_MAX, " done=");
    append_int(out, OUT_MAX, done_count);
    append_text(out, OUT_MAX, " est=");
    append_int(out, OUT_MAX, estimate_sum);
    append_text(out, OUT_MAX, " logged=");
    append_int(out, OUT_MAX, logged_sum);
    append_text(out, OUT_MAX, " avg_progress=");
    append_int(out, OUT_MAX, average);
    append_text(out, OUT_MAX, " overdue=");
    append_int(out, OUT_MAX, overdue);
}

#include "app.h"

static int compare_task_id(const void *left, const void *right) {
    Task *a = *(Task * const *)left;
    Task *b = *(Task * const *)right;
    return strcmp(a->id, b->id);
}

void cmd_list(Store *store, char **args, int argc, char *out) {
    Task *rows[MAX_TASKS];
    char filter_member[ID_MAX];
    char filter_status[8];
    char keyword[ID_MAX];
    int use_member = 0;
    int use_status = 0;
    int total = 0;
    int shown = 0;
    int i;
    if (argc > 2) {
        copy_text(out, OUT_MAX, "ERR ARG");
        return;
    }
    copy_text(filter_member, sizeof(filter_member), "");
    copy_text(filter_status, sizeof(filter_status), "");
    if (argc >= 1) {
        copy_text(keyword, sizeof(keyword), args[0]);
        to_upper(keyword);
        if (strcmp(keyword, "ALL") != 0) {
            copy_text(filter_member, sizeof(filter_member), args[0]);
            use_member = 1;
            if (find_member(store, filter_member) == NULL) {
                copy_text(out, OUT_MAX, "ERR NOTFOUND");
                return;
            }
        }
    }
    if (argc == 2) {
        if (!parse_status(args[1], filter_status)) {
            copy_text(out, OUT_MAX, "ERR ARG");
            return;
        }
        use_status = 1;
    }
    for (i = 0; i < store->task_count; i += 1) {
        rows[total] = &store->tasks[i];
        total += 1;
    }
    qsort(rows, (size_t)total, sizeof(Task *), compare_task_id);
    copy_text(out, OUT_MAX, "");
    for (i = 0; i < total; i += 1) {
        Task *task = rows[i];
        if (use_member && strcmp(task->assignee, filter_member) != 0) {
            continue;
        }
        if (use_status && strcmp(task->status, filter_status) != 0) {
            continue;
        }
        if (shown > 0) {
            append_text(out, OUT_MAX, "\n");
        }
        append_text(out, OUT_MAX, "LIST ");
        append_text(out, OUT_MAX, task->id);
        append_text(out, OUT_MAX, " ");
        append_text(out, OUT_MAX, task->assignee);
        append_text(out, OUT_MAX, " ");
        append_text(out, OUT_MAX, task->status);
        append_text(out, OUT_MAX, " ");
        append_int(out, OUT_MAX, task->priority);
        append_text(out, OUT_MAX, " ");
        append_int(out, OUT_MAX, task->deadline);
        append_text(out, OUT_MAX, " ");
        append_int(out, OUT_MAX, progress_of(task));
        shown += 1;
    }
    if (shown > 0) {
        append_text(out, OUT_MAX, "\n");
    }
    append_text(out, OUT_MAX, "END ");
    append_int(out, OUT_MAX, shown);
}

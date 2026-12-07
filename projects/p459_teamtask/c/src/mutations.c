#include "app.h"

void cmd_member(Store *store, char **args, int argc, char *out) {
    int capacity = 0;
    if (argc != 3) {
        copy_text(out, OUT_MAX, "ERR ARG");
        return;
    }
    if (!valid_id(args[0]) || !valid_id(args[1])) {
        copy_text(out, OUT_MAX, "ERR ARG");
        return;
    }
    if (!parse_int(args[2], &capacity)) {
        copy_text(out, OUT_MAX, "ERR ARG");
        return;
    }
    if (!in_range(capacity, 0, 100000)) {
        copy_text(out, OUT_MAX, "ERR RANGE");
        return;
    }
    if (find_member(store, args[0]) != NULL) {
        copy_text(out, OUT_MAX, "ERR EXISTS");
        return;
    }
    if (store->member_count >= MAX_MEMBERS) {
        copy_text(out, OUT_MAX, "ERR RANGE");
        return;
    }
    Member *member = &store->members[store->member_count];
    copy_text(member->id, ID_MAX, args[0]);
    copy_text(member->name, ID_MAX, args[1]);
    member->capacity = capacity;
    store->member_count += 1;
    record_add(store, KIND_MEMBER_ADD, args[0]);
    copy_text(out, OUT_MAX, "OK MEMBER ");
    append_text(out, OUT_MAX, args[0]);
}

void cmd_task(Store *store, char **args, int argc, char *out) {
    int priority = 0;
    int deadline = 0;
    int estimate = 0;
    char title[TITLE_MAX];
    if (argc < 6) {
        copy_text(out, OUT_MAX, "ERR ARG");
        return;
    }
    join_title(args, 5, argc, title, sizeof(title));
    if (!valid_id(args[0]) || !valid_id(args[1])) {
        copy_text(out, OUT_MAX, "ERR ARG");
        return;
    }
    if (strlen(title) > 120) {
        copy_text(out, OUT_MAX, "ERR ARG");
        return;
    }
    if (!parse_int(args[2], &priority) || !parse_int(args[3], &deadline) || !parse_int(args[4], &estimate)) {
        copy_text(out, OUT_MAX, "ERR ARG");
        return;
    }
    if (!in_range(priority, 1, 5)) {
        copy_text(out, OUT_MAX, "ERR RANGE");
        return;
    }
    if (!in_range(deadline, 0, 100000)) {
        copy_text(out, OUT_MAX, "ERR RANGE");
        return;
    }
    if (!in_range(estimate, 1, 100000)) {
        copy_text(out, OUT_MAX, "ERR RANGE");
        return;
    }
    if (find_task(store, args[0]) != NULL) {
        copy_text(out, OUT_MAX, "ERR EXISTS");
        return;
    }
    if (find_member(store, args[1]) == NULL) {
        copy_text(out, OUT_MAX, "ERR NOTFOUND");
        return;
    }
    if (store->task_count >= MAX_TASKS) {
        copy_text(out, OUT_MAX, "ERR RANGE");
        return;
    }
    Task *task = &store->tasks[store->task_count];
    copy_text(task->id, ID_MAX, args[0]);
    copy_text(task->title, TITLE_MAX, title);
    copy_text(task->assignee, ID_MAX, args[1]);
    task->priority = priority;
    task->deadline = deadline;
    task->estimate = estimate;
    task->logged = 0;
    copy_text(task->status, 8, "TODO");
    store->task_count += 1;
    record_add(store, KIND_TASK_ADD, args[0]);
    copy_text(out, OUT_MAX, "OK TASK ");
    append_text(out, OUT_MAX, args[0]);
}

void cmd_assign(Store *store, char **args, int argc, char *out) {
    Task *task;
    if (argc != 2) {
        copy_text(out, OUT_MAX, "ERR ARG");
        return;
    }
    task = find_task(store, args[0]);
    if (task == NULL) {
        copy_text(out, OUT_MAX, "ERR NOTFOUND");
        return;
    }
    if (find_member(store, args[1]) == NULL) {
        copy_text(out, OUT_MAX, "ERR NOTFOUND");
        return;
    }
    if (strcmp(task->assignee, args[1]) == 0) {
        copy_text(out, OUT_MAX, "ERR STATE");
        return;
    }
    record_prev(store, KIND_ASSIGN, args[0], task);
    copy_text(task->assignee, ID_MAX, args[1]);
    copy_text(out, OUT_MAX, "OK ASSIGN ");
    append_text(out, OUT_MAX, args[0]);
}

void cmd_log(Store *store, char **args, int argc, char *out) {
    Task *task;
    int minutes = 0;
    if (argc != 2) {
        copy_text(out, OUT_MAX, "ERR ARG");
        return;
    }
    task = find_task(store, args[0]);
    if (task == NULL) {
        copy_text(out, OUT_MAX, "ERR NOTFOUND");
        return;
    }
    if (!parse_int(args[1], &minutes)) {
        copy_text(out, OUT_MAX, "ERR ARG");
        return;
    }
    if (!in_range(minutes, 1, 100000)) {
        copy_text(out, OUT_MAX, "ERR RANGE");
        return;
    }
    if (strcmp(task->status, "DONE") == 0) {
        copy_text(out, OUT_MAX, "ERR STATE");
        return;
    }
    if (task->logged + minutes > 1000000) {
        copy_text(out, OUT_MAX, "ERR RANGE");
        return;
    }
    record_prev(store, KIND_LOG, args[0], task);
    task->logged += minutes;
    copy_text(out, OUT_MAX, "OK LOG ");
    append_text(out, OUT_MAX, args[0]);
}

void cmd_status(Store *store, char **args, int argc, char *out) {
    Task *task;
    char status[8];
    if (argc != 2) {
        copy_text(out, OUT_MAX, "ERR ARG");
        return;
    }
    if (!parse_status(args[1], status)) {
        copy_text(out, OUT_MAX, "ERR ARG");
        return;
    }
    task = find_task(store, args[0]);
    if (task == NULL) {
        copy_text(out, OUT_MAX, "ERR NOTFOUND");
        return;
    }
    if (strcmp(task->status, status) == 0) {
        copy_text(out, OUT_MAX, "ERR STATE");
        return;
    }
    record_prev(store, KIND_STATUS, args[0], task);
    copy_text(task->status, 8, status);
    copy_text(out, OUT_MAX, "OK STATUS ");
    append_text(out, OUT_MAX, args[0]);
}

void cmd_del(Store *store, char **args, int argc, char *out) {
    Task *task;
    int index;
    if (argc != 1) {
        copy_text(out, OUT_MAX, "ERR ARG");
        return;
    }
    task = find_task(store, args[0]);
    if (task == NULL) {
        copy_text(out, OUT_MAX, "ERR NOTFOUND");
        return;
    }
    index = task_index(store, args[0]);
    record_prev(store, KIND_TASK_DEL, args[0], task);
    remove_task_at(store, index);
    copy_text(out, OUT_MAX, "OK DEL ");
    append_text(out, OUT_MAX, args[0]);
}

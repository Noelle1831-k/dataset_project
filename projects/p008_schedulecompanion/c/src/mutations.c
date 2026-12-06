#include "app.h"

int compare_alloc(const Task *left, const Task *right) {
    int left_weight = -(left->priority * 100 + (100 - left->progress));
    int right_weight = -(right->priority * 100 + (100 - right->progress));
    if (left_weight != right_weight) {
        return left_weight < right_weight ? -1 : 1;
    }
    if (left->duration != right->duration) {
        return left->duration < right->duration ? -1 : 1;
    }
    return compare_id(left, right);
}

static int overlaps(int start, int duration, const int *starts, const int *ends, int count) {
    int end = start + duration;
    int i;
    for (i = 0; i < count; i++) {
        if (start < ends[i] && starts[i] < end) {
            return 1;
        }
    }
    return 0;
}

int greedy_allocate(Task **pending, int count, int *interval_starts, int *interval_ends,
                    int *interval_count, Task **assigned, int *last_end) {
    Task *queue[MAX_TASKS];
    Task *retry[MAX_TASKS];
    int queue_count = count;
    int assigned_count = 0;
    int cursor = 0;
    int rounds = 0;
    int i;
    for (i = 0; i < count; i++) {
        queue[i] = pending[i];
    }
    sort_tasks(queue, queue_count, compare_alloc);
    while (queue_count > 0 && rounds <= count) {
        int retry_count = 0;
        rounds++;
        for (i = 0; i < queue_count; i++) {
            Task *task = queue[i];
            int start = cursor;
            if (!overlaps(start, task->duration, interval_starts, interval_ends, *interval_count)) {
                task->slot = start > 0 ? start : 1;
                interval_starts[*interval_count] = task->slot;
                interval_ends[*interval_count] = task_end(task);
                (*interval_count)++;
                cursor = task_end(task);
                assigned[assigned_count] = task;
                assigned_count++;
                continue;
            }
            {
                int next = -1;
                int k;
                for (k = 0; k < *interval_count; k++) {
                    if (interval_ends[k] >= start) {
                        next = interval_ends[k];
                        break;
                    }
                }
                cursor = next > cursor ? next : cursor + 1;
                retry[retry_count] = task;
                retry_count++;
            }
        }
        for (i = 0; i < retry_count; i++) {
            queue[i] = retry[i];
        }
        queue_count = retry_count;
    }
    *last_end = cursor;
    return assigned_count;
}

void cmd_add(Store *store, History *history, const TokenList *tokens) {
    int id = 0;
    int priority = 0;
    int duration = 0;
    Task task;
    if (tokens->count != 5) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_int(tokens->tokens[1], &id) || id <= 0) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (store_find(store, id) >= 0) {
        printf("ERR DUP_ID\n");
        return;
    }
    if (!parse_int(tokens->tokens[3], &priority) || !parse_int(tokens->tokens[4], &duration)) {
        printf("ERR BAD_INT\n");
        return;
    }
    if (priority < 0 || priority > 10 || duration < 1 || duration > 480) {
        printf("ERR RANGE\n");
        return;
    }
    history_push(history, store, "ADD");
    task.id = id;
    snprintf(task.title, sizeof(task.title), "%s", tokens->tokens[2]);
    task.priority = priority;
    task.duration = duration;
    task.slot = 0;
    task.progress = 0;
    if (!store_add(store, &task)) {
        printf("ERR FULL\n");
        return;
    }
    printf("OK ADD %d %d %d\n", id, priority, duration);
}

void cmd_set(Store *store, History *history, const TokenList *tokens) {
    int id = 0;
    int value = 0;
    int lo = 0;
    int hi = 10;
    int index;
    const char *field;
    Task *task;
    if (tokens->count != 4) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_int(tokens->tokens[1], &id) || id <= 0) {
        printf("ERR BAD_ID\n");
        return;
    }
    field = tokens->tokens[2];
    if (!is_field_name(field)) {
        printf("ERR FIELD\n");
        return;
    }
    index = store_find(store, id);
    if (index < 0) {
        printf("ERR NO_ID\n");
        return;
    }
    task = &store->tasks[index];
    if (strcmp(field, "title") == 0) {
        history_push(history, store, "SET");
        snprintf(task->title, sizeof(task->title), "%s", tokens->tokens[3]);
        printf("OK SET %d title %s\n", id, tokens->tokens[3]);
        return;
    }
    if (!parse_int(tokens->tokens[3], &value)) {
        printf("ERR BAD_INT\n");
        return;
    }
    if (strcmp(field, "duration") == 0) {
        lo = 1;
        hi = 480;
    } else if (strcmp(field, "slot") == 0) {
        hi = DAY_MINUTES;
    } else if (strcmp(field, "progress") == 0) {
        hi = 100;
    }
    if (value < lo || value > hi) {
        printf("ERR RANGE\n");
        return;
    }
    if (strcmp(field, "slot") == 0 && value > 0) {
        value = store_free_slot(store, index, value);
    }
    history_push(history, store, "SET");
    if (strcmp(field, "priority") == 0) {
        task->priority = value;
    } else if (strcmp(field, "duration") == 0) {
        task->duration = value;
    } else if (strcmp(field, "slot") == 0) {
        task->slot = value;
    } else {
        task->progress = value;
    }
    printf("OK SET %d %s %d\n", id, field, value);
}

void cmd_del(Store *store, History *history, const TokenList *tokens) {
    int id = 0;
    if (tokens->count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_int(tokens->tokens[1], &id) || id <= 0) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (store_find(store, id) < 0) {
        printf("ERR NO_ID\n");
        return;
    }
    history_push(history, store, "DEL");
    store_remove(store, id);
    printf("OK DEL %d\n", id);
}

void cmd_alloc(Store *store, History *history, const TokenList *tokens) {
    Task *ordered[MAX_TASKS];
    Task *pending[MAX_TASKS];
    Task *assigned[MAX_TASKS];
    int interval_starts[MAX_TASKS];
    int interval_ends[MAX_TASKS];
    int interval_count = 0;
    int pending_count = 0;
    int assigned_count = 0;
    int ordered_count;
    int cursor = 0;
    int i;
    if (tokens->count != 1) {
        printf("ERR ARGS\n");
        return;
    }
    history_push(history, store, "ALLOC");
    ordered_count = store_sorted(store, ordered);
    for (i = 0; i < ordered_count; i++) {
        if (ordered[i]->slot > 0) {
            interval_starts[interval_count] = ordered[i]->slot;
            interval_ends[interval_count] = task_end(ordered[i]);
            interval_count++;
        } else {
            pending[pending_count] = ordered[i];
            pending_count++;
        }
    }
    assigned_count = greedy_allocate(pending, pending_count, interval_starts, interval_ends,
                                    &interval_count, assigned, &cursor);
    sort_tasks(assigned, assigned_count, compare_id);
    for (i = 0; i < assigned_count; i++) {
        printf("ALLOC %d %d %d\n", assigned[i]->id, assigned[i]->slot, task_end(assigned[i]));
    }
    printf("ALLOC_DONE %d %d\n", assigned_count, cursor);
}

void cmd_progress(Store *store, History *history, const TokenList *tokens) {
    int id = 0;
    int delta = 0;
    int index;
    int value;
    Task *task;
    if (tokens->count != 3) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_int(tokens->tokens[1], &id) || !parse_int(tokens->tokens[2], &delta)) {
        printf("ERR BAD_INT\n");
        return;
    }
    if (id <= 0) {
        printf("ERR BAD_ID\n");
        return;
    }
    index = store_find(store, id);
    if (index < 0) {
        printf("ERR NO_ID\n");
        return;
    }
    history_push(history, store, "PROGRESS");
    task = &store->tasks[index];
    value = task->progress + delta;
    if (value > 100) {
        value = 100;
    } else if (value < 0) {
        value = 0;
    }
    task->progress = value;
    printf("PROGRESS %d %d %s\n", id, value, status_name(task_status(task)));
}

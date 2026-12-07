#include "app.h"

bool matches_filter(const Task *task, const char *category, bool wild_category,
                    const char *status, bool wild_status)
{
    if (!wild_category && strcmp(task->category, category) != 0) {
        return false;
    }
    if (!wild_status && strcmp(task->status, status) != 0) {
        return false;
    }
    return true;
}

int select_tasks(Store *store, const char *category, bool wild_category,
                 const char *status, bool wild_status, Task *picked)
{
    int count = 0;
    int i = 0;
    while (i < store->count) {
        const Task *task = &store->tasks[i];
        if (matches_filter(task, category, wild_category, status, wild_status)) {
            picked[count] = *task;
            count += 1;
        }
        i += 1;
    }
    return count;
}

int listing_compare(const void *left, const void *right)
{
    const Task *a = (const Task *)left;
    const Task *b = (const Task *)right;
    if (a->deadline != b->deadline) {
        return a->deadline < b->deadline ? -1 : 1;
    }
    return strcmp(a->tid, b->tid);
}

int sort_listing(Task *tasks, int count)
{
    qsort(tasks, (size_t)count, sizeof(Task), listing_compare);
    return count;
}

void format_task(const Task *task, char *buffer, size_t size)
{
    snprintf(buffer, size, "TASK %s %s %s %s %d %d %d %d %d",
             task->tid, task->name, task->category, task->status,
             task->deadline, task->estimate, task->spent,
             task->done_day, score_of(task));
}

static bool valid_status(const char *status)
{
    return strcmp(status, STATUS_OPEN) == 0 ||
           strcmp(status, STATUS_ACTIVE) == 0 ||
           strcmp(status, STATUS_DONE) == 0;
}

void run_list(Store *store, char args[MAX_TOKENS][MAX_TOKEN + 1], int argc,
              Outcome *out)
{
    if (argc != 2) {
        outcome_err(out, "ARG");
        return;
    }
    bool wild_category = false;
    bool wild_status = false;
    if (!parse_filter(args[0], &wild_category)) {
        outcome_err(out, "ARG");
        return;
    }
    if (!parse_filter(args[1], &wild_status)) {
        outcome_err(out, "ARG");
        return;
    }
    if (!wild_status && !valid_status(args[1])) {
        outcome_err(out, "ARG");
        return;
    }
    Task picked[MAX_TASKS];
    int count = select_tasks(store, args[0], wild_category,
                             args[1], wild_status, picked);
    sort_listing(picked, count);
    char line[MAX_LINE_LEN];
    snprintf(line, sizeof(line), "LIST %d", count);
    outcome_ok(out, line);
    int i = 0;
    while (i < count) {
        format_task(&picked[i], line, sizeof(line));
        outcome_add(out, line);
        i += 1;
    }
    outcome_add(out, "END");
}

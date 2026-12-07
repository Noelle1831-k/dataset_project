#include "common.h"

static int compare_tasks(const void *left, const void *right) {
    const Task *a = (const Task *)left;
    const Task *b = (const Task *)right;
    if (a->priority != b->priority) return a->priority > b->priority ? -1 : 1;
    if (a->due != b->due) return a->due < b->due ? -1 : 1;
    return strcmp(a->id, b->id);
}

int srch_filter(const Registry *registry, const char *status, int64_t min_priority, Task out[], int max) {
    int count = 0;
    for (int64_t index = 0; index < registry->count && count < max; index++) {
        const Task *task = &registry->items[index];
        if (strcmp(status, "ANY") != 0 && strcmp(task->status, status) != 0) continue;
        if (task->priority < min_priority) continue;
        out[count++] = *task;
    }
    qsort(out, (size_t)count, sizeof(Task), compare_tasks);
    return count;
}

static int compare_rows(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->done_points != b->done_points) return a->done_points > b->done_points ? -1 : 1;
    if (a->done_count != b->done_count) return a->done_count > b->done_count ? -1 : 1;
    return strcmp(a->owner, b->owner);
}

int srch_leaderboard(const Registry *registry, int64_t limit, RankRow out[], int max) {
    char names[MAX_TASKS][33];
    int name_count = 0;
    for (int64_t index = 0; index < registry->count; index++) {
        const char *owner = registry->items[index].owner;
        int found = 0;
        for (int name = 0; name < name_count; name++) {
            if (strcmp(names[name], owner) == 0) { found = 1; break; }
        }
        if (!found && name_count < MAX_TASKS) strcpy(names[name_count++], owner);
    }
    int row_count = 0;
    for (int name = 0; name < name_count; name++) {
        RankRow row;
        memset(&row, 0, sizeof(row));
        strcpy(row.owner, names[name]);
        for (int64_t index = 0; index < registry->count; index++) {
            const Task *task = &registry->items[index];
            if (strcmp(task->owner, row.owner) == 0 && strcmp(task->status, "DONE") == 0) {
                row.done_count++;
                row.done_points += task->points;
            }
        }
        out[row_count++] = row;
    }
    qsort(out, (size_t)row_count, sizeof(RankRow), compare_rows);
    if (row_count > limit) row_count = (int)limit;
    if (row_count > max) row_count = max;
    return row_count;
}

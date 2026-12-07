#include "app.h"

void query_render_task(const Task *task) {
    char deps[512];
    format_deps(task->deps, task->ndeps, deps, (int)sizeof(deps));
    printf("TASK %d %d %d %d %s\n", task->id, task->dur, task->prio,
           task->deadline, deps);
}

int query_list(const Store *store) {
    int index = 0;
    while (index < store->count) {
        query_render_task(&store->tasks[index]);
        index += 1;
    }
    return store->count;
}

int query_filter(const Store *store, int prio_min, int dl_max) {
    int index = 0;
    int matched = 0;
    while (index < store->count) {
        const Task *task = &store->tasks[index];
        index += 1;
        if (task->prio < prio_min) {
            continue;
        }
        if (task->deadline > dl_max) {
            continue;
        }
        query_render_task(task);
        matched += 1;
    }
    return matched;
}

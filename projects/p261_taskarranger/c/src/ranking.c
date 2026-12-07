#include "app.h"

static bool rank_before(const Task *a, const Task *b) {
    if (a->priority != b->priority) {
        return a->priority > b->priority;
    }
    if (a->duration != b->duration) {
        return a->duration < b->duration;
    }
    return strcmp(a->task_id, b->task_id) < 0;
}

static int compare_rank(const void *left, const void *right) {
    const Task *a = *(const Task *const *)left;
    const Task *b = *(const Task *const *)right;
    if (rank_before(a, b)) {
        return -1;
    }
    if (rank_before(b, a)) {
        return 1;
    }
    return 0;
}

void render_top(const Store *store, char args[][MAX_TOKEN], int nargs) {
    if (nargs != 1) {
        printf("ERR ARGS\n");
        return;
    }
    int limit = 0;
    if (!parse_int(args[0], &limit) || limit < 1 || limit > 999) {
        printf("ERR K\n");
        return;
    }
    const Task **hits = NULL;
    if (store->count > 0) {
        hits = (const Task **)malloc(sizeof(Task *) * (size_t)store->count);
        if (hits == NULL) {
            printf("ERR FULL\n");
            return;
        }
    }
    for (int i = 0; i < store->count; i += 1) {
        hits[i] = &store->items[i];
    }
    if (store->count > 1) {
        qsort(hits, (size_t)store->count, sizeof(Task *), compare_rank);
    }
    int keep = store->count;
    if (keep > limit) {
        keep = limit;
    }
    printf("TOP %d\n", keep);
    char line[128];
    for (int i = 0; i < keep; i += 1) {
        task_render(hits[i], line, sizeof(line));
        printf("%s\n", line);
    }
    free(hits);
}

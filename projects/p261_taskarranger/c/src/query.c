#include "app.h"

static bool listing_before(const Task *a, const Task *b) {
    bool a_scheduled = a->start >= 0;
    bool b_scheduled = b->start >= 0;
    if (a_scheduled != b_scheduled) {
        return a_scheduled;
    }
    if (a_scheduled && a->start != b->start) {
        return a->start < b->start;
    }
    return strcmp(a->task_id, b->task_id) < 0;
}

static int compare_listing(const void *left, const void *right) {
    const Task *a = *(const Task *const *)left;
    const Task *b = *(const Task *const *)right;
    if (listing_before(a, b)) {
        return -1;
    }
    if (listing_before(b, a)) {
        return 1;
    }
    return 0;
}

static const char *parse_filter(char args[][MAX_TOKEN], int nargs, const char **category,
                                int *min_priority, int *max_duration) {
    if (nargs != 3) {
        return "ARGS";
    }
    *category = args[0];
    if (strcmp(args[0], "*") != 0 && !valid_category(args[0])) {
        return "CAT";
    }
    if (!parse_int(args[1], min_priority) || *min_priority < 0 || *min_priority > 5) {
        return "PRIO";
    }
    if (!parse_int(args[2], max_duration)) {
        return "DUR";
    }
    if (*max_duration != 0 && !valid_duration(*max_duration)) {
        return "DUR";
    }
    return NULL;
}

void render_list(const Store *store, char args[][MAX_TOKEN], int nargs) {
    const char *category = NULL;
    int min_priority = 0;
    int max_duration = 0;
    const char *error = parse_filter(args, nargs, &category, &min_priority, &max_duration);
    if (error != NULL) {
        printf("ERR %s\n", error);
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
    int count = 0;
    for (int i = 0; i < store->count; i += 1) {
        const Task *task = &store->items[i];
        if (strcmp(category, "*") != 0 && strcmp(task->category, category) != 0) {
            continue;
        }
        if (task->priority < min_priority) {
            continue;
        }
        if (max_duration > 0 && task->duration > max_duration) {
            continue;
        }
        hits[count] = task;
        count += 1;
    }
    if (count > 1) {
        qsort(hits, (size_t)count, sizeof(Task *), compare_listing);
    }
    printf("LIST %d\n", count);
    char line[128];
    for (int i = 0; i < count; i += 1) {
        task_render(hits[i], line, sizeof(line));
        printf("%s\n", line);
    }
    free(hits);
}

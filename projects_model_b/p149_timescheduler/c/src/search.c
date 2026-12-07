#include "common.h"

static SortKey search_sort_key = SORT_ID;
static bool search_descending = false;

static int compare_tasks(const void *left_raw, const void *right_raw) {
    const Task *left = (const Task *)left_raw;
    const Task *right = (const Task *)right_raw;
    int comparison = 0;
    if (search_sort_key == SORT_TITLE) {
        comparison = strcmp(left->title, right->title);
    } else if (search_sort_key == SORT_PRIORITY) {
        comparison = left->priority < right->priority ? -1 : (left->priority > right->priority ? 1 : 0);
    } else if (search_sort_key == SORT_DURATION) {
        comparison = left->duration < right->duration ? -1 : (left->duration > right->duration ? 1 : 0);
    } else if (search_sort_key == SORT_START) {
        comparison = left->start < right->start ? -1 : (left->start > right->start ? 1 : 0);
    } else {
        comparison = strcmp(left->id, right->id);
    }
    if (search_descending) {
        comparison = -comparison;
    }
    if (comparison != 0) {
        return comparison;
    }
    return strcmp(left->id, right->id);
}

static int compare_leaderboard(const void *left_raw, const void *right_raw) {
    const Task *left = (const Task *)left_raw;
    const Task *right = (const Task *)right_raw;
    if (left->priority != right->priority) {
        return left->priority > right->priority ? -1 : 1;
    }
    if (left->duration != right->duration) {
        return left->duration < right->duration ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

static bool matches(const Task *task, const FilterSpec *spec) {
    if (spec->has_status && task->status != spec->status) {
        return false;
    }
    if (task->priority < spec->pmin || task->priority > spec->pmax) {
        return false;
    }
    if (spec->scheduled_mode == 1 && !dom_scheduled(task)) {
        return false;
    }
    if (spec->scheduled_mode == 0 && dom_scheduled(task)) {
        return false;
    }
    return true;
}

StatusCode srch_filter(const Registry *registry, const FilterSpec *spec, Buf *out) {
    Task *selected = NULL;
    size_t amount = 0;
    size_t limit = (size_t)spec->limit;
    if (registry->count > 0) {
        selected = (Task *)malloc(registry->count * sizeof(Task));
        if (selected == NULL) {
            return ST_INTERNAL;
        }
    }
    for (size_t index = 0; index < registry->count; index++) {
        if (matches(&registry->items[index], spec)) {
            selected[amount++] = registry->items[index];
        }
    }
    search_sort_key = spec->sort_key;
    search_descending = spec->descending;
    if (amount > 1) {
        qsort(selected, amount, sizeof(Task), compare_tasks);
    }
    if (amount > limit) {
        amount = limit;
    }
    for (size_t index = 0; index < amount; index++) {
        dom_render(&selected[index], out);
    }
    free(selected);
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *registry, int64_t count, Buf *out) {
    Task *ordered = NULL;
    size_t amount = registry->count;
    if (amount > 0) {
        ordered = (Task *)malloc(amount * sizeof(Task));
        if (ordered == NULL) {
            return ST_INTERNAL;
        }
        memcpy(ordered, registry->items, amount * sizeof(Task));
        if (amount > 1) {
            qsort(ordered, amount, sizeof(Task), compare_leaderboard);
        }
    }
    if ((int64_t)amount > count) {
        amount = (size_t)count;
    }
    for (size_t index = 0; index < amount; index++) {
        buf_appendf(out, "rank=%zu id=%s priority=%" PRId64 " duration=%" PRId64 "\n",
                    index + 1, ordered[index].id, ordered[index].priority, ordered[index].duration);
    }
    free(ordered);
    return ST_OK;
}

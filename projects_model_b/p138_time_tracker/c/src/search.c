#include "common.h"

void srch_filter(const Registry *reg, const char *selector, Task **out,
                 int *out_count) {
    int count = 0;
    for (int i = 0; i < reg->count; ++i) {
        Task *task = (Task *)&reg->items[i];
        if (strcmp(selector, "ALL") == 0 ||
            strcmp(task->category, selector) == 0) {
            out[count] = task;
            ++count;
        }
    }
    *out_count = count;
}

static int srch_compare(const void *first, const void *second) {
    Task *left = *(Task *const *)first;
    Task *right = *(Task *const *)second;
    if (left->actual != right->actual) {
        return left->actual > right->actual ? -1 : 1;
    }
    if (left->sessions != right->sessions) {
        return left->sessions > right->sessions ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

void srch_rank(Task **items, int count) {
    qsort(items, (size_t)count, sizeof(Task *), srch_compare);
}

void srch_top(Task **items, int count, int limit, Task **out,
              int *out_count) {
    srch_rank(items, count);
    int chosen = 0;
    for (int i = 0; i < count; ++i) {
        if (chosen >= limit) {
            break;
        }
        out[chosen] = items[i];
        ++chosen;
    }
    *out_count = chosen;
}

int srch_scan_alerts(Task **items, int count) {
    int total = 0;
    for (int i = 0; i < count; ++i) {
        if (dom_is_alert(items[i])) {
            ++total;
        }
    }
    return total;
}

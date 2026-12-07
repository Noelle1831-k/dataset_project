// Range scans, case-insensitive title search and row formatting.

#include "app.h"

bool parse_window(char **parts, int nparts, int *lo, int *hi, const char **err) {
    int left = 0;
    int right = 0;
    bool ok = nparts >= 2 && parse_int(parts[0], &left) && parse_int(parts[1], &right);
    if (!ok) {
        *err = "ERR ARGS";
        return false;
    }
    if (left < 0 || right > DAY_MIN || left > right) {
        *err = "ERR RANGE";
        return false;
    }
    *lo = left;
    *hi = right;
    return true;
}

static int cmp_list(const void *pa, const void *pb) {
    const Task *a = (const Task *)pa;
    const Task *b = (const Task *)pb;
    if (a->start != b->start) {
        return a->start < b->start ? -1 : 1;
    }
    if (a->prio != b->prio) {
        return a->prio > b->prio ? -1 : 1;
    }
    if (a->tid != b->tid) {
        return a->tid < b->tid ? -1 : 1;
    }
    return 0;
}

void list_order(Task *rows, int n) {
    qsort(rows, (size_t)n, sizeof(Task), cmp_list);
}

int range_scan(Store *st, int lo, int hi, Task *rows) {
    int count = 0;
    for (int i = 0; i < st->count; i += 1) {
        if (st->tasks[i].start >= lo && st->tasks[i].start <= hi) {
            rows[count] = st->tasks[i];
            count += 1;
        }
    }
    list_order(rows, count);
    return count;
}

int keyword_scan(Store *st, const char *needle, Task *rows) {
    char want[1024];
    to_lower_copy(needle, want, sizeof(want));
    int count = 0;
    for (int i = 0; i < st->count; i += 1) {
        if (text_contains_ci(st->tasks[i].title, want)) {
            rows[count] = st->tasks[i];
            count += 1;
        }
    }
    list_order(rows, count);
    return count;
}

void format_task(const Task *task, char *out, size_t cap) {
    snprintf(out, cap, "%d %d %d %d %s", task->tid, task->prio, task->start, task_end(task), task->title);
}

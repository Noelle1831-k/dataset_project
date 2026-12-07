#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Task *a = *(Task *const *)left;
    const Task *b = *(Task *const *)right;
    if (a->priority != b->priority) {
        return a->priority > b->priority ? -1 : 1;
    }
    if (a->start != b->start) {
        return a->start < b->start ? -1 : 1;
    }
    if (a->duration != b->duration) {
        return a->duration > b->duration ? -1 : 1;
    }
    if (a->ident != b->ident) {
        return a->ident < b->ident ? -1 : 1;
    }
    return 0;
}

void ranking_print(Store *store, FILE *out, long long limit) {
    Task *rows[STORE_CAP];
    int count = store->count;
    for (int index = 0; index < count; index += 1) {
        rows[index] = store->items[index];
    }
    qsort(rows, (size_t)count, sizeof(Task *), compare_rank);
    int shown = count;
    if (limit < (long long)count) {
        shown = (int)limit;
    }
    fprintf(out, "RANK %d\n", shown);
    for (int index = 0; index < shown; index += 1) {
        Task *task = rows[index];
        fprintf(out, "ITEM %d %lld %d %d\n", index + 1, task->ident,
                task->priority, task->start);
    }
}

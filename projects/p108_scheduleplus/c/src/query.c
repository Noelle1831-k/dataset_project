#include "app.h"

static int cmp_window(const void *pa, const void *pb) {
    const Task *a = (const Task *)pa;
    const Task *b = (const Task *)pb;
    if (a->start != b->start) {
        return a->start < b->start ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int cmp_id(const void *pa, const void *pb) {
    const Task *a = (const Task *)pa;
    const Task *b = (const Task *)pb;
    return strcmp(a->id, b->id);
}

static int cmp_pair(const void *pa, const void *pb) {
    const IdPair *a = (const IdPair *)pa;
    const IdPair *b = (const IdPair *)pb;
    int left = strcmp(a->left, b->left);
    if (left != 0) {
        return left;
    }
    return strcmp(a->right, b->right);
}

int list_window(const TaskStore *store, int start, int end, Task *rows, int max_rows) {
    int count = 0;
    int i = 0;
    while (i < store->count && count < max_rows) {
        const Task *task = &store->tasks[i];
        if (task->start < end && end_of(task) > start) {
            rows[count] = *task;
            count += 1;
        }
        i += 1;
    }
    qsort(rows, (size_t)count, sizeof(Task), cmp_window);
    return count;
}

bool overlap_pair(const Task *a, const Task *b) {
    return a->start < end_of(b) && b->start < end_of(a);
}

int conflict_pairs(const TaskStore *store, IdPair *pairs, int max_pairs) {
    if (store->count <= 0) {
        return 0;
    }
    Task *sorted = (Task *)malloc(sizeof(Task) * (size_t)store->count);
    if (sorted == NULL) {
        return 0;
    }
    memcpy(sorted, store->tasks, sizeof(Task) * (size_t)store->count);
    qsort(sorted, (size_t)store->count, sizeof(Task), cmp_id);
    int count = 0;
    int i = 0;
    while (i < store->count) {
        int j = i + 1;
        while (j < store->count) {
            if (overlap_pair(&sorted[i], &sorted[j]) && count < max_pairs) {
                strncpy(pairs[count].left, sorted[i].id, MAX_ID_LEN);
                pairs[count].left[MAX_ID_LEN] = '\0';
                strncpy(pairs[count].right, sorted[j].id, MAX_ID_LEN);
                pairs[count].right[MAX_ID_LEN] = '\0';
                count += 1;
            }
            j += 1;
        }
        i += 1;
    }
    free(sorted);
    qsort(pairs, (size_t)count, sizeof(IdPair), cmp_pair);
    return count;
}

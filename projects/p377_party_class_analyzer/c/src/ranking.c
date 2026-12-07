#include "app.h"

int class_score(const ClassItem *item) {
    return item->atk * 3 + item->dfn * 2 + item->util * 4 + role_bonus(item->role);
}

static int score_compare(const void *left, const void *right) {
    const ClassItem *a = *(const ClassItem *const *)left;
    const ClassItem *b = *(const ClassItem *const *)right;
    int delta = class_score(b) - class_score(a);
    if (delta != 0) {
        return delta;
    }
    return strcmp(a->cid, b->cid);
}

void sorted_classes(Store *store, ClassItem *out[], int *count) {
    int total = store->class_count;
    for (int index = 0; index < total; index += 1) {
        out[index] = &store->classes[index];
    }
    *count = total;
    qsort(out, (size_t)total, sizeof(ClassItem *), score_compare);
}

void ranking_top(Store *store, int k) {
    ClassItem *items[MAX_CLASSES];
    int count = 0;
    sorted_classes(store, items, &count);
    int limit = k;
    if (limit > count) {
        limit = count;
    }
    printf("RANK k=%d count=%d\n", k, limit);
    for (int position = 0; position < limit; position += 1) {
        ClassItem *item = items[position];
        printf("POS %d %s %d\n", position + 1, item->cid, class_score(item));
    }
}

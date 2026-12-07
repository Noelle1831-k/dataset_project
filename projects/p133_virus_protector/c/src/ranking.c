#include "app.h"

bool comes_before(const Threat *left, const Threat *right) {
    if (left->severity != right->severity) {
        return left->severity > right->severity;
    }
    if (left->size != right->size) {
        return left->size > right->size;
    }
    return strcmp(left->ident, right->ident) < 0;
}

static int compare_records(const void *left, const void *right) {
    const Threat *a = (const Threat *)left;
    const Threat *b = (const Threat *)right;
    if (comes_before(a, b)) {
        return -1;
    }
    if (comes_before(b, a)) {
        return 1;
    }
    return 0;
}

void rank_threats(Threat *items, int count) {
    if (count > 1) {
        qsort(items, (size_t)count, sizeof(Threat), compare_records);
    }
}

void apply_top_k(Threat *items, int *count, int limit) {
    (void)items;
    if (limit < 0) {
        limit = 0;
    }
    if (*count > limit) {
        *count = limit;
    }
}

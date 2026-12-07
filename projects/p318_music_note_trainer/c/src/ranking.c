#include "app.h"

int accuracy_bp(const Exercise *item) {
    if (item->attempts == 0) {
        return 0;
    }
    long long value = (long long)item->correct * 10000;
    return (int)(value / item->attempts);
}

int compare_rank(const void *left, const void *right) {
    const Exercise *first = *(Exercise *const *)left;
    const Exercise *second = *(Exercise *const *)right;
    int firstAccuracy = accuracy_bp(first);
    int secondAccuracy = accuracy_bp(second);
    if (firstAccuracy != secondAccuracy) {
        return firstAccuracy > secondAccuracy ? -1 : 1;
    }
    if (first->attempts != second->attempts) {
        return first->attempts > second->attempts ? -1 : 1;
    }
    if (first->id != second->id) {
        return first->id < second->id ? -1 : 1;
    }
    return 0;
}

void ranking_sort(Exercise **rows, int count) {
    if (count > 1) {
        qsort(rows, (size_t)count, sizeof(Exercise *), compare_rank);
    }
}

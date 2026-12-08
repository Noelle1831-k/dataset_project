#include "common.h"

static int run_compare(const void *left, const void *right) {
    const Run *a = (const Run *)left;
    const Run *b = (const Run *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    return strcmp(a->driver, b->driver);
}

int srch_filter(const Run *runs, int count, const char *car, int64_t minimum, Run *out) {
    int selected = 0;
    for (int index = 0; index < count; index++) {
        if ((strcmp(car, "all") == 0 || strcmp(car, runs[index].car) == 0) &&
            runs[index].score >= minimum) {
            out[selected] = runs[index];
            selected++;
        }
    }
    if (selected > 1) {
        qsort(out, (size_t)selected, sizeof(Run), run_compare);
    }
    return selected;
}

int srch_top(const Run *runs, int count, int top, Run *out) {
    if (count > 0) {
        memcpy(out, runs, sizeof(Run) * (size_t)count);
        qsort(out, (size_t)count, sizeof(Run), run_compare);
    }
    return count < top ? count : top;
}

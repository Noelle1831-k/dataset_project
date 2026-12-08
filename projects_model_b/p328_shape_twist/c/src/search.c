#include "common.h"

int srch_find(const Shape shapes[], int count, const char *id) {
    for (int index = 0; index < count; index++) {
        if (strcmp(shapes[index].id, id) == 0) {
            return index;
        }
    }
    return -1;
}

int srch_collides(const Shape shapes[], int count, const int cells[][2], int n,
                  const char *ignore_id) {
    for (int index = 0; index < count; index++) {
        if (ignore_id != NULL && strcmp(shapes[index].id, ignore_id) == 0) {
            continue;
        }
        for (int cell = 0; cell < shapes[index].n; cell++) {
            for (int candidate = 0; candidate < n; candidate++) {
                if (shapes[index].cells[cell][0] == cells[candidate][0] &&
                    shapes[index].cells[cell][1] == cells[candidate][1]) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

static int srch_compare_shape(const void *left, const void *right) {
    const Shape *a = (const Shape *)left;
    const Shape *b = (const Shape *)right;
    return strcmp(a->id, b->id);
}

int srch_sorted(const Shape shapes[], int count, Shape out[MAX_SHAPES]) {
    for (int index = 0; index < count; index++) {
        out[index] = shapes[index];
    }
    qsort(out, (size_t)count, sizeof(Shape), srch_compare_shape);
    return count;
}

int srch_filter_kind(const Shape shapes[], int count, char kind,
                     Shape out[MAX_SHAPES]) {
    int selected = 0;
    for (int index = 0; index < count; index++) {
        if (shapes[index].kind == kind) {
            out[selected] = shapes[index];
            selected++;
        }
    }
    return selected;
}

int srch_used_cells(const Shape shapes[], int count) {
    int total = 0;
    for (int index = 0; index < count; index++) {
        total += shapes[index].n;
    }
    return total;
}

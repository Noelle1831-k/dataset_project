#include "app.h"

int filter_structures(const Colony *colony, int kind, Structure out[MAX_STRUCTURES]) {
    int count = 0;
    int index;
    for (index = 0; index < colony->nstructs; index += 1) {
        if (kind == KIND_ALL || colony->structures[index].kind == kind) {
            out[count] = colony->structures[index];
            count += 1;
        }
    }
    return count;
}

void type_counts(const Colony *colony, int counts[5]) {
    int index;
    for (index = 0; index < 5; index += 1) {
        counts[index] = 0;
    }
    for (index = 0; index < colony->nstructs; index += 1) {
        counts[colony->structures[index].kind] += 1;
    }
}

int level_extremes(const Structure *items, int count, int *low, int *high) {
    if (count <= 0) {
        *low = 0;
        *high = 0;
        return 0;
    }
    *low = items[0].level;
    *high = items[0].level;
    for (int index = 0; index < count; index += 1) {
        if (items[index].level < *low) {
            *low = items[index].level;
        }
        if (items[index].level > *high) {
            *high = items[index].level;
        }
    }
    return count;
}

int level_total(const Structure *items, int count) {
    int total = 0;
    for (int index = 0; index < count; index += 1) {
        total += items[index].level;
    }
    return total;
}

#include "app.h"

static const char *TYPE_NAMES[5] = {"planet", "moon", "dwarf", "asteroid", "comet"};

static int compare_int(const void *left, const void *right) {
    int first = *(const int *)left;
    int second = *(const int *)right;
    if (first < second) {
        return -1;
    }
    if (first > second) {
        return 1;
    }
    return 0;
}

static int type_index(const char *type) {
    for (int index = 0; index < 5; index += 1) {
        if (strcmp(TYPE_NAMES[index], type) == 0) {
            return index;
        }
    }
    return 0;
}

void print_stats(Store *state) {
    int count = state->count;
    if (count == 0) {
        printf("COUNT 0\nDIST_TOTAL 0\nDIST_MEAN 0\nRADIUS_MEDIAN 0\n");
        printf("MOONS_TOTAL 0\nTOP_TYPE none\nEND 0\n");
        return;
    }
    int total_dist = 0;
    int total_moons = 0;
    int radii[MAX_BODIES];
    int type_counts[5] = {0, 0, 0, 0, 0};
    for (int index = 0; index < count; index += 1) {
        Body *body = &state->items[index];
        total_dist += body->dist;
        total_moons += body->moons;
        radii[index] = body->radius;
        int code = type_index(body->type);
        type_counts[code] += 1;
    }
    qsort(radii, (size_t)count, sizeof(int), compare_int);
    int median = radii[(count - 1) / 2];
    int winner = 0;
    for (int index = 1; index < 5; index += 1) {
        if (type_counts[index] > type_counts[winner]) {
            winner = index;
        } else if (type_counts[index] == type_counts[winner] &&
                   strcmp(TYPE_NAMES[index], TYPE_NAMES[winner]) < 0) {
            winner = index;
        }
    }
    printf("COUNT %d\n", count);
    printf("DIST_TOTAL %d\n", total_dist);
    printf("DIST_MEAN %d\n", total_dist / count);
    printf("RADIUS_MEDIAN %d\n", median);
    printf("MOONS_TOTAL %d\n", total_moons);
    printf("TOP_TYPE %s\n", TYPE_NAMES[winner]);
    printf("END %d\n", count);
}

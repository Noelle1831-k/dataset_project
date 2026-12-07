#include "app.h"

int ranking_compare(const Device *left, const Device *right) {
    if (left->risk != right->risk) {
        return left->risk > right->risk ? -1 : 1;
    }
    if (left->trust != right->trust) {
        return left->trust < right->trust ? -1 : 1;
    }
    int by_id = strcmp(left->id, right->id);
    if (by_id != 0) {
        return by_id < 0 ? -1 : 1;
    }
    return 0;
}

static int pointer_compare(const void *left, const void *right) {
    Device *const *left_device = (Device *const *)left;
    Device *const *right_device = (Device *const *)right;
    return ranking_compare(*left_device, *right_device);
}

void ranking_sort(Device **devices, int count) {
    if (count > 1) {
        qsort(devices, (size_t)count, sizeof(Device *), pointer_compare);
    }
}

int ranking_top(Device **devices, int count, int limit) {
    ranking_sort(devices, count);
    if (limit < count) {
        return limit;
    }
    return count;
}

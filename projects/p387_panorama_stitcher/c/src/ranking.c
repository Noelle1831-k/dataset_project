#include "app.h"

long long area_of(const Frame *frame) {
    return (long long)frame->w * (long long)frame->h;
}

static int compare_align(const void *left_ptr, const void *right_ptr) {
    Frame *left = *(Frame * const *)left_ptr;
    Frame *right = *(Frame * const *)right_ptr;
    if (left->x != right->x) {
        return left->x < right->x ? -1 : 1;
    }
    if (left->y != right->y) {
        return left->y < right->y ? -1 : 1;
    }
    return strcmp(left->fid, right->fid);
}

static int compare_rank(const void *left_ptr, const void *right_ptr) {
    Frame *left = *(Frame * const *)left_ptr;
    Frame *right = *(Frame * const *)right_ptr;
    long long left_area = area_of(left);
    long long right_area = area_of(right);
    if (left_area != right_area) {
        return left_area > right_area ? -1 : 1;
    }
    if (left->lum != right->lum) {
        return left->lum > right->lum ? -1 : 1;
    }
    return strcmp(left->fid, right->fid);
}

int order_for_align(Store *store, Frame *out[]) {
    int index = 0;
    while (index < store->count) {
        out[index] = &store->frames[index];
        index++;
    }
    qsort(out, (size_t)store->count, sizeof(Frame *), compare_align);
    return store->count;
}

void rank_ids(const Store *store, int limit, IdList *result) {
    Frame *ordered[CAPACITY];
    int index = 0;
    while (index < store->count) {
        ordered[index] = (Frame *)&store->frames[index];
        index++;
    }
    qsort(ordered, (size_t)store->count, sizeof(Frame *), compare_rank);
    int chosen = store->count;
    if (limit < chosen) {
        chosen = limit;
    }
    result->count = chosen;
    index = 0;
    while (index < chosen) {
        strcpy(result->ids[index], ordered[index]->fid);
        index++;
    }
}

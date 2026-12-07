#include "app.h"

static int compare_rank(const void *left_ptr, const void *right_ptr) {
    Clip *left = *((Clip * const *)left_ptr);
    Clip *right = *((Clip * const *)right_ptr);
    long long left_duration = left->end - left->start;
    long long right_duration = right->end - right->start;
    if (left_duration != right_duration) {
        return left_duration > right_duration ? -1 : 1;
    }
    if (left->start != right->start) {
        return left->start < right->start ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

void rank_clips(Store *store, const char *count_text) {
    long long count = 0;
    if (!parse_int(count_text, &count)) {
        printf("ERR ARG\n");
        return;
    }
    if (count <= 0 || count > 1000) {
        printf("ERR RANGE\n");
        return;
    }
    Clip *ordered[MAX_CLIPS];
    int total = clips_in_id_order(store, ordered, MAX_CLIPS);
    qsort(ordered, (size_t)total, sizeof(Clip *), compare_rank);
    long long position = 1;
    int index = 0;
    int printed = 0;
    while (index < total) {
        if (position > count) {
            break;
        }
        long long duration = ordered[index]->end - ordered[index]->start;
        printf("RANK %lld %s %lld\n", position, ordered[index]->id, duration);
        position += 1;
        printed += 1;
        index += 1;
    }
    if (printed == 0) {
        printf("NONE\n");
    }
}

#include "app.h"

static int compare_records(const void *left_ptr, const void *right_ptr) {
    const CascadeRecord *left = (const CascadeRecord *)left_ptr;
    const CascadeRecord *right = (const CascadeRecord *)right_ptr;
    if (left->gain != right->gain) {
        return right->gain - left->gain;
    }
    if (left->combo != right->combo) {
        return right->combo - left->combo;
    }
    if (left->cleared != right->cleared) {
        return right->cleared - left->cleared;
    }
    if (left->move < right->move) {
        return -1;
    }
    if (left->move > right->move) {
        return 1;
    }
    return 0;
}

void rank_query(const Game *game, int limit, char *out, size_t cap) {
    if (game->cascade_count == 0) {
        snprintf(out, cap, "RANK 0");
        return;
    }
    size_t bytes = (size_t)game->cascade_count * sizeof(CascadeRecord);
    CascadeRecord *ordered = (CascadeRecord *)malloc(bytes);
    if (ordered == NULL) {
        snprintf(out, cap, "RANK 0");
        return;
    }
    memcpy(ordered, game->cascades, bytes);
    qsort(ordered, (size_t)game->cascade_count, sizeof(CascadeRecord),
        compare_records);
    int count = game->cascade_count;
    if (limit < count) {
        count = limit;
    }
    int used = snprintf(out, cap, "RANK %d", count);
    for (int i = 0; i < count; i += 1) {
        if (used < 0 || (size_t)used >= cap) {
            break;
        }
        const CascadeRecord *record = &ordered[i];
        int written = snprintf(out + used, cap - (size_t)used,
            " %d:%d:%d:%d", record->move, record->combo,
            record->cleared, record->gain);
        if (written < 0) {
            break;
        }
        used += written;
    }
    free(ordered);
}

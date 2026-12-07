#include "app.h"

static int compare_rows(const void *left_value, const void *right_value) {
    const Image *left = (const Image *)left_value;
    const Image *right = (const Image *)right_value;
    if (left->saved != right->saved) {
        if (left->saved > right->saved) {
            return -1;
        }
        return 1;
    }
    if (left->image_id < right->image_id) {
        return -1;
    }
    if (left->image_id > right->image_id) {
        return 1;
    }
    return 0;
}

const char *rank_print(State *state, long long limit) {
    Image rows[MAX_IMAGES];
    int count = 0;
    int index = 0;
    long long selected = 0;
    if (limit < 1) {
        return "BAD_K";
    }
    for (index = 0; index < state->table.count; index += 1) {
        const Image *item = table_at_const(&state->table, index);
        if (strcmp(item->status, "DONE") == 0) {
            rows[count] = *item;
            count += 1;
        }
    }
    if (count == 0) {
        return "NO_DATA";
    }
    qsort(rows, (size_t)count, sizeof(Image), compare_rows);
    selected = limit < (long long)count ? limit : (long long)count;
    printf("RANK %lld\n", selected);
    for (index = 0; index < (int)selected; index += 1) {
        long long source = image_source_bytes(&rows[index]);
        long long ratio = rows[index].out_bytes * 10000 / source;
        printf("R %d %d %lld %lld\n", index + 1, rows[index].image_id,
               rows[index].saved, ratio);
    }
    return NULL;
}

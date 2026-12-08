#include "common.h"

static void sort_rows(Path **rows, int64_t count) {
    int64_t index;
    for (index = 1; index < count; index++) {
        Path *current = rows[index];
        int64_t scan = index - 1;
        while (scan >= 0 && dom_compare(rows[scan], current) > 0) {
            rows[scan + 1] = rows[scan];
            scan--;
        }
        rows[scan + 1] = current;
    }
}

int64_t srch_select(Registry *reg, int64_t lo, int64_t hi, int64_t min_len,
                    Path **rows, int64_t max_rows) {
    int64_t index;
    int64_t count = 0;
    for (index = 0; index < reg->path_count && count < max_rows; index++) {
        Path *path = &reg->paths[index];
        int64_t number;
        if (path->count == 0) {
            continue;
        }
        number = path->tiles[0].num;
        if (number < lo || number > hi) {
            continue;
        }
        if (path->count < min_len) {
            continue;
        }
        rows[count] = path;
        count++;
    }
    sort_rows(rows, count);
    return count;
}

int64_t srch_top(Registry *reg, int64_t k, Path **rows, int64_t max_rows) {
    int64_t index;
    int64_t count = 0;
    for (index = 0; index < reg->path_count && count < max_rows; index++) {
        rows[count] = &reg->paths[index];
        count++;
    }
    sort_rows(rows, count);
    if (k < count) {
        count = k;
    }
    return count;
}

#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

static void collect_lengths(const Registry *reg, int64_t *vals, int64_t *count) {
    int64_t index;
    *count = 0;
    for (index = 0; index < reg->path_count; index++) {
        vals[*count] = reg->paths[index].count;
        (*count)++;
    }
    qsort(vals, (size_t)*count, sizeof(int64_t), compare_i64);
}

void met_print_stats(const Registry *reg) {
    int64_t vals[NC_MAX_PATHS];
    int64_t count = 0;
    int64_t total = 0;
    int64_t mean = 0;
    int64_t median = 0;
    int64_t p90 = 0;
    int64_t best = 0;
    int64_t index;
    collect_lengths(reg, vals, &count);
    for (index = 0; index < count; index++) {
        total += vals[index];
        if (reg->paths[index].score > best) {
            best = reg->paths[index].score;
        }
    }
    if (count > 0) {
        mean = total / count;
        if (count % 2 == 1) {
            median = vals[count / 2];
        } else {
            median = (vals[count / 2 - 1] + vals[count / 2]) / 2;
        }
        {
            int64_t rank = (90 * count + 99) / 100;
            if (rank < 1) {
                rank = 1;
            }
            if (rank > count) {
                rank = count;
            }
            p90 = vals[rank - 1];
        }
    }
    printf("OK STATS tiles=%" PRId64 " paths=%" PRId64 " links=%" PRId64 "\n",
           reg->tile_count, count, reg->links);
    printf("mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64 " best=%" PRId64 "\n",
           mean, median, p90, best);
}

void met_print_rows(Path *const *rows, int64_t count) {
    int64_t index;
    for (index = 0; index < count; index++) {
        printf("PATH head=%" PRId64 " len=%" PRId64 " score=%" PRId64 "\n",
               rows[index]->head, rows[index]->count, rows[index]->score);
    }
}

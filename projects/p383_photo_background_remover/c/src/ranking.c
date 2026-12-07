#include "app.h"

static int rank_compare(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->ratio != b->ratio) {
        if (a->ratio > b->ratio) {
            return -1;
        }
        return 1;
    }
    return strcmp(a->image_id, b->image_id);
}

int rank_entries(const Store *store, RankRow *rows) {
    int count = 0;
    for (int i = 0; i < store->count; ++i) {
        const Image *image = &store->images[i];
        int subj = 0;
        int total = image->width * image->height;
        for (int j = 0; j < total; ++j) {
            if (image->mask[j] == 0) {
                subj += 1;
            }
        }
        rows[count].ratio = coverage_bps(subj, total);
        snprintf(rows[count].image_id, sizeof(rows[count].image_id), "%s", image->image_id);
        rows[count].subj = subj;
        count += 1;
    }
    qsort(rows, (size_t)count, sizeof(RankRow), rank_compare);
    return count;
}

int cmd_top(Store *store, History *history, char **args, int argc) {
    (void)history;
    if (!need_argc(argc, 1)) {
        return 0;
    }
    long long limit;
    if (!parse_int(args[0], &limit)) {
        return 0;
    }
    if (!in_range(limit, 1, 100)) {
        return 0;
    }
    RankRow rows[MAX_IMAGES];
    int total = rank_entries(store, rows);
    int shown = total;
    if ((int)limit < shown) {
        shown = (int)limit;
    }
    printf("TOP %d\n", shown);
    for (int i = 0; i < shown; ++i) {
        printf("%d %s %d %d\n", i + 1, rows[i].image_id, rows[i].ratio, rows[i].subj);
    }
    return 1;
}

int best_subject_mean(const Store *store) {
    RankRow rows[MAX_IMAGES];
    int count = rank_entries(store, rows);
    if (count == 0) {
        return 0;
    }
    int pos = store_find(store, rows[0].image_id);
    if (pos < 0) {
        return 0;
    }
    return subject_mean(&store->images[pos]);
}

#include "app.h"

int compare_rank(const void *left, const void *right) {
    const Asset *first = *(const Asset *const *)left;
    const Asset *second = *(const Asset *const *)right;
    if (first->weight != second->weight) {
        if (first->weight > second->weight) {
            return -1;
        }
        return 1;
    }
    return strcmp(first->asset_id, second->asset_id);
}

Asset **rank_assets(const Store *store, const char *tag, int limit,
                    int *count) {
    int matched = 0;
    Asset **pool = filter_assets(store, "*", tag, &matched);
    *count = 0;
    if (pool == NULL || matched == 0) {
        free(pool);
        return NULL;
    }
    qsort(pool, (size_t)matched, sizeof(Asset *), compare_rank);
    int keep = matched;
    if (limit >= 0 && limit < keep) {
        keep = limit;
    }
    *count = keep;
    return pool;
}

#include "app.h"

static int compare_ranked(const void *left, const void *right) {
    const Asset *first = *(const Asset *const *)left;
    const Asset *second = *(const Asset *const *)right;
    long long first_score = analytics_score(first);
    long long second_score = analytics_score(second);
    if (first_score > second_score) {
        return -1;
    }
    if (first_score < second_score) {
        return 1;
    }
    if (first->asset_id < second->asset_id) {
        return -1;
    }
    if (first->asset_id > second->asset_id) {
        return 1;
    }
    return 0;
}

size_t ranked_assets(const Store *store, long long limit, const Asset **chosen, size_t capacity) {
    size_t count = 0;
    size_t index = 0;
    if (limit <= 0 || capacity == 0) {
        return 0;
    }
    while (index < store->asset_count && count < capacity) {
        chosen[count] = &store->assets[index];
        count += 1;
        index += 1;
    }
    if (count > 1) {
        qsort((void *)chosen, count, sizeof(const Asset *), compare_ranked);
    }
    if (limit < (long long)count) {
        return (size_t)limit;
    }
    return count;
}

void report_top(const Store *store, int argc, char **argv, FILE *out) {
    long long limit = 0;
    if (argc != 1) {
        fprintf(out, "ERR ARG\n");
        return;
    }
    if (!parse_int(argv[0], 0, 1000, &limit)) {
        fprintf(out, "ERR ARG\n");
        return;
    }
    size_t capacity = store->asset_count;
    const Asset **chosen = NULL;
    if (capacity > 0) {
        chosen = (const Asset **)malloc(capacity * sizeof(const Asset *));
        if (chosen == NULL) {
            fprintf(out, "ERR ARG\n");
            return;
        }
    }
    size_t count = ranked_assets(store, limit, chosen, capacity);
    fprintf(out, "TOP %zu\n", count);
    size_t index;
    for (index = 0; index < count; index += 1) {
        const Asset *asset = chosen[index];
        fprintf(out, "RANK %zu %d %s %lld %lld %lld\n", index + 1, asset->asset_id,
                asset->name, analytics_score(asset), asset->risk, asset->findings);
    }
    free(chosen);
}

int ranking_best_id(const Store *store) {
    if (store->asset_count == 0) {
        return -1;
    }
    const Asset **chosen = (const Asset **)malloc(store->asset_count * sizeof(const Asset *));
    if (chosen == NULL) {
        return -1;
    }
    ranked_assets(store, 1, chosen, store->asset_count);
    int best = chosen[0]->asset_id;
    free(chosen);
    return best;
}

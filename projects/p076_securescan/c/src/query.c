#include "app.h"

static int compare_assets(const void *left, const void *right) {
    const Asset *first = *(const Asset *const *)left;
    const Asset *second = *(const Asset *const *)right;
    if (first->asset_id < second->asset_id) {
        return -1;
    }
    if (first->asset_id > second->asset_id) {
        return 1;
    }
    return 0;
}

void report_range(const Store *store, int argc, char **argv, FILE *out) {
    long long minimum = 0;
    long long maximum = 0;
    if (argc != 3) {
        fprintf(out, "ERR ARG\n");
        return;
    }
    if (!parse_int(argv[1], 0, 100, &minimum) ||
        !parse_int(argv[2], 0, 100, &maximum)) {
        fprintf(out, "ERR ARG\n");
        return;
    }
    if (minimum > maximum || !valid_kind(argv[0])) {
        fprintf(out, "ERR ARG\n");
        return;
    }
    size_t capacity = store->asset_count;
    const Asset **selected = NULL;
    if (capacity > 0) {
        selected = (const Asset **)malloc(capacity * sizeof(const Asset *));
        if (selected == NULL) {
            fprintf(out, "ERR ARG\n");
            return;
        }
    }
    size_t count = 0;
    size_t index;
    for (index = 0; index < store->asset_count; index += 1) {
        const Asset *asset = &store->assets[index];
        if (strcmp(asset->kind, argv[0]) == 0 && asset->risk >= minimum && asset->risk <= maximum) {
            selected[count] = asset;
            count += 1;
        }
    }
    if (count > 1) {
        qsort(selected, count, sizeof(const Asset *), compare_assets);
    }
    fprintf(out, "RANGE %zu\n", count);
    for (index = 0; index < count; index += 1) {
        const Asset *asset = selected[index];
        fprintf(out, "ITEM %d %s %s %lld %lld\n", asset->asset_id, asset->name, asset->kind,
                asset->risk, analytics_score(asset));
    }
    free(selected);
}

size_t matching_ids(const Store *store, const char *kind,
                    long long minimum, long long maximum) {
    size_t count = 0;
    size_t index;
    for (index = 0; index < store->asset_count; index += 1) {
        const Asset *asset = &store->assets[index];
        if (strcmp(asset->kind, kind) == 0 && asset->risk >= minimum && asset->risk <= maximum) {
            count += 1;
        }
    }
    return count;
}

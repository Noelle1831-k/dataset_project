#include "app.h"

int asset_matches(const Asset *asset, const char *category, const char *tag) {
    if (strcmp(category, "*") != 0 && strcmp(asset->category, category) != 0) {
        return 0;
    }
    if (strcmp(tag, "*") == 0) {
        return 1;
    }
    for (int index = 0; index < asset->tag_count; index += 1) {
        if (strcmp(asset->tags[index], tag) == 0) {
            return 1;
        }
    }
    return 0;
}

int compare_asset_id(const void *left, const void *right) {
    const Asset *first = *(const Asset *const *)left;
    const Asset *second = *(const Asset *const *)right;
    return strcmp(first->asset_id, second->asset_id);
}

Asset **filter_assets(const Store *store, const char *category,
                      const char *tag, int *count) {
    *count = 0;
    for (int index = 0; index < store->count; index += 1) {
        if (asset_matches(&store->items[index], category, tag)) {
            *count += 1;
        }
    }
    if (*count == 0) {
        return NULL;
    }
    Asset **selected = malloc((size_t)*count * sizeof(Asset *));
    if (selected == NULL) {
        *count = 0;
        return NULL;
    }
    int position = 0;
    for (int index = 0; index < store->count; index += 1) {
        if (asset_matches(&store->items[index], category, tag)) {
            selected[position] = &store->items[index];
            position += 1;
        }
    }
    qsort(selected, (size_t)*count, sizeof(Asset *), compare_asset_id);
    return selected;
}

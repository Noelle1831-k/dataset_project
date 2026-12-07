#include "app.h"

int score_of(const Asset *asset) {
    return asset_score(asset);
}

static int compare_assets(const void *left_ptr, const void *right_ptr) {
    const Asset *left = *(const Asset *const *)left_ptr;
    const Asset *right = *(const Asset *const *)right_ptr;
    int left_score = score_of(left);
    int right_score = score_of(right);
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    int left_area = left->width * left->height;
    int right_area = right->width * right->height;
    if (left_area != right_area) {
        return left_area > right_area ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

void order_assets(const Asset *assets[], int count) {
    if (count > 1) {
        qsort(assets, (size_t)count, sizeof(Asset *), compare_assets);
    }
}

int top_assets(const State *state, int count, int wanted, const Asset *rows[]) {
    int filtered = 0;
    for (int i = 0; i < state->asset_count; ++i) {
        const Asset *asset = &state->assets[i];
        if (wanted == FMT_NONE
            || (asset->exports > 0 && asset->last_format == wanted)) {
            rows[filtered] = asset;
            filtered += 1;
        }
    }
    order_assets(rows, filtered);
    if (filtered > count) {
        return count;
    }
    return filtered;
}

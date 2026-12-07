#include "common.h"

static int compare_id(const void *left_ptr, const void *right_ptr) {
    const Photo *left = (const Photo *)left_ptr;
    const Photo *right = (const Photo *)right_ptr;
    return strcmp(left->photo_id, right->photo_id);
}

static int compare_score(const void *left_ptr, const void *right_ptr) {
    const Photo *left = (const Photo *)left_ptr;
    const Photo *right = (const Photo *)right_ptr;
    int64_t left_score = dom_score(left);
    int64_t right_score = dom_score(right);
    if (left_score < right_score) {
        return -1;
    }
    if (left_score > right_score) {
        return 1;
    }
    return compare_id(left_ptr, right_ptr);
}

static int compare_intensity(const void *left_ptr, const void *right_ptr) {
    const Photo *left = (const Photo *)left_ptr;
    const Photo *right = (const Photo *)right_ptr;
    if (left->intensity < right->intensity) {
        return -1;
    }
    if (left->intensity > right->intensity) {
        return 1;
    }
    return compare_id(left_ptr, right_ptr);
}

static int compare_rank(const void *left_ptr, const void *right_ptr) {
    const Photo *left = (const Photo *)left_ptr;
    const Photo *right = (const Photo *)right_ptr;
    int64_t left_score = dom_score(left);
    int64_t right_score = dom_score(right);
    if (left_score < right_score) {
        return 1;
    }
    if (left_score > right_score) {
        return -1;
    }
    if (left->revisions < right->revisions) {
        return 1;
    }
    if (left->revisions > right->revisions) {
        return -1;
    }
    return compare_id(left_ptr, right_ptr);
}

bool srch_passes(const Photo *photo, const char *filter_name, int64_t minimum, int64_t maximum) {
    if (filter_name != NULL && strcmp(photo->filter_name, filter_name) != 0) {
        return false;
    }
    if (minimum >= 0 && photo->intensity < minimum) {
        return false;
    }
    if (maximum >= 0 && photo->intensity > maximum) {
        return false;
    }
    return true;
}

int srch_select(const Registry *registry, const char *filter_name, int64_t minimum, int64_t maximum,
                Photo *out, int cap) {
    int count = 0;
    for (int index = 0; index < registry->count && count < cap; ++index) {
        if (srch_passes(&registry->photos[index], filter_name, minimum, maximum)) {
            out[count++] = registry->photos[index];
        }
    }
    return count;
}

void srch_order(Photo *photos, int count, const char *order) {
    if (strcmp(order, "score") == 0) {
        qsort(photos, (size_t)count, sizeof(Photo), compare_score);
    } else if (strcmp(order, "intensity") == 0) {
        qsort(photos, (size_t)count, sizeof(Photo), compare_intensity);
    } else {
        qsort(photos, (size_t)count, sizeof(Photo), compare_id);
    }
}

int srch_leaderboard(const Registry *registry, int64_t top, Photo *out, int cap) {
    int count = srch_select(registry, NULL, -1, -1, out, cap);
    qsort(out, (size_t)count, sizeof(Photo), compare_rank);
    int limit = top < 0 ? 0 : (top > count ? count : (int)top);
    return srch_truncate(out, count, limit);
}

int srch_truncate(Photo *photos, int count, int64_t top) {
    (void)photos;
    if (top < 0) {
        return 0;
    }
    if (top > count) {
        return count;
    }
    return (int)top;
}

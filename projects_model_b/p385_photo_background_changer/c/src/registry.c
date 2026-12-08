#include "common.h"

int reg_count(const Registry *registry) {
    return registry->count;
}

Photo *reg_get(Registry *registry, const char *photo_id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->photos[index].photo_id, photo_id) == 0) {
            return &registry->photos[index];
        }
    }
    return NULL;
}

const Photo *reg_get_const(const Registry *registry, const char *photo_id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->photos[index].photo_id, photo_id) == 0) {
            return &registry->photos[index];
        }
    }
    return NULL;
}

bool reg_add(Registry *registry, const Photo *photo) {
    if (registry->count >= MAX_PHOTOS ||
        reg_get(registry, photo->photo_id) != NULL) {
        return false;
    }
    registry->photos[registry->count++] = *photo;
    return true;
}

bool reg_replace(Registry *registry, const Photo *photo) {
    Photo *slot = reg_get(registry, photo->photo_id);
    if (slot == NULL) {
        return false;
    }
    *slot = *photo;
    return true;
}

static int reg_compare_ids(const void *left, const void *right) {
    const Photo *a = left;
    const Photo *b = right;
    return strcmp(a->photo_id, b->photo_id);
}

int reg_all(const Registry *registry, Photo *out, int cap) {
    int copied = 0;
    for (int index = 0; index < registry->count && copied < cap; ++index) {
        out[copied++] = registry->photos[index];
    }
    qsort(out, (size_t)copied, sizeof(Photo), reg_compare_ids);
    return copied;
}

StyleCounts reg_style_counts(const Registry *registry) {
    StyleCounts counts = {0, 0, 0};
    for (int index = 0; index < registry->count; ++index) {
        const char *style = registry->photos[index].bg_style;
        if (strcmp(style, "color") == 0) {
            counts.color += 1;
        } else if (strcmp(style, "blur") == 0) {
            counts.blur += 1;
        } else if (strcmp(style, "gradient") == 0) {
            counts.gradient += 1;
        }
    }
    return counts;
}

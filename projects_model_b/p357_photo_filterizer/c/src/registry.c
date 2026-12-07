#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

Photo *reg_find(Registry *registry, const char *photo_id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->photos[index].photo_id, photo_id) == 0) {
            return &registry->photos[index];
        }
    }
    return NULL;
}

bool reg_add(Registry *registry, const Photo *photo, Status *status) {
    if (reg_find(registry, photo->photo_id) != NULL) {
        st_set(status, ST_BAD_ARG, "DUPLICATE");
        return false;
    }
    if (registry->count >= MAX_PHOTOS) {
        st_set(status, ST_EMPTY, "EMPTY");
        return false;
    }
    registry->photos[registry->count] = *photo;
    registry->count += 1;
    return true;
}

Photo *reg_require(Registry *registry, const char *photo_id, Status *status) {
    Photo *photo = reg_find(registry, photo_id);
    if (photo == NULL) {
        st_set(status, ST_NOT_FOUND, "NOT_FOUND");
        return NULL;
    }
    return photo;
}

int64_t reg_total_pixels(const Registry *registry) {
    int64_t total = 0;
    for (int index = 0; index < registry->count; ++index) {
        total += registry->photos[index].pixels;
    }
    return total;
}

int64_t reg_count_filter(const Registry *registry, const char *filter_name) {
    int64_t total = 0;
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->photos[index].filter_name, filter_name) == 0) {
            total += 1;
        }
    }
    return total;
}

int64_t reg_size(const Registry *registry) {
    return (int64_t)registry->count;
}

void reg_mark_edit(Registry *registry) {
    registry->edits += 1;
}

void reg_mark_rollback(Registry *registry) {
    registry->rollbacks += 1;
}

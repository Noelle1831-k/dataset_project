#include "common.h"

static bool is_edit_filter(const char *name) {
    return strcmp(name, "bw") == 0 || strcmp(name, "sepia") == 0 ||
           strcmp(name, "vintage") == 0 || strcmp(name, "artistic") == 0;
}

bool dom_build_photo(Photo *photo, const char *photo_id, int64_t pixels, Status *status) {
    if (pixels < 1 || pixels > 1000000) {
        st_set(status, ST_BAD_ARG, "RANGE");
        return false;
    }
    memset(photo, 0, sizeof(*photo));
    snprintf(photo->photo_id, sizeof(photo->photo_id), "%s", photo_id);
    photo->pixels = pixels;
    snprintf(photo->filter_name, sizeof(photo->filter_name), "none");
    photo->intensity = 0;
    photo->revisions = 0;
    return true;
}

int64_t dom_score(const Photo *photo) {
    return photo->pixels / 100 + photo->intensity * 7 + photo->revisions * 3;
}

Snapshot dom_snapshot(const Photo *photo) {
    Snapshot snapshot;
    snprintf(snapshot.filter_name, sizeof(snapshot.filter_name), "%s", photo->filter_name);
    snapshot.intensity = photo->intensity;
    snapshot.revisions = photo->revisions;
    return snapshot;
}

void dom_restore(Photo *photo, const Snapshot *snapshot) {
    snprintf(photo->filter_name, sizeof(photo->filter_name), "%s", snapshot->filter_name);
    photo->intensity = snapshot->intensity;
    photo->revisions = snapshot->revisions;
}

bool dom_decode_filter(const char *name, Status *status) {
    if (!is_edit_filter(name)) {
        st_set(status, ST_BAD_ARG, "ARG");
        return false;
    }
    return true;
}

bool dom_validate_apply(const Photo *photo, const char *filter_name, int64_t intensity, Status *status) {
    if (strcmp(filter_name, "artistic") == 0 && photo->pixels < 10000) {
        st_set(status, ST_BAD_ARG, "POLICY");
        return false;
    }
    if (intensity < 0 || intensity > 100) {
        st_set(status, ST_BAD_ARG, "RANGE");
        return false;
    }
    return true;
}

bool dom_validate_update(const Photo *photo, int64_t intensity, Status *status) {
    if (strcmp(photo->filter_name, "none") == 0) {
        st_set(status, ST_BAD_ARG, "POLICY");
        return false;
    }
    if (intensity < 0 || intensity > 100) {
        st_set(status, ST_BAD_ARG, "RANGE");
        return false;
    }
    return true;
}

bool dom_apply_edit(Photo *photo, const char *filter_name, int64_t intensity) {
    snprintf(photo->filter_name, sizeof(photo->filter_name), "%s", filter_name);
    photo->intensity = intensity;
    photo->revisions += 1;
    return intensity >= 90;
}

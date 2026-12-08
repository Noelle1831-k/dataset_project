#include "common.h"

bool srch_is_field(const char *name) {
    return strcmp(name, "exposure") == 0 || strcmp(name, "width") == 0 ||
           strcmp(name, "height") == 0 || strcmp(name, "rotation") == 0 ||
           strcmp(name, "overlap") == 0 || strcmp(name, "tint") == 0;
}

int64_t srch_field_value(const Frame *frame, const char *name) {
    if (strcmp(name, "width") == 0) {
        return frame->width;
    }
    if (strcmp(name, "height") == 0) {
        return frame->height;
    }
    if (strcmp(name, "rotation") == 0) {
        return frame->rotation;
    }
    if (strcmp(name, "overlap") == 0) {
        return frame->overlap;
    }
    if (strcmp(name, "tint") == 0) {
        return frame->tint;
    }
    return frame->exposure;
}

static bool frame_before(const Frame *left, const Frame *right, const char *field, bool descending) {
    int64_t a = srch_field_value(left, field);
    int64_t b = srch_field_value(right, field);
    if (a != b) {
        return descending ? a > b : a < b;
    }
    return strcmp(left->id, right->id) < 0;
}

int srch_filter(const Frame *frames, int count, const char *field, int64_t low, int64_t high,
                const char *sort_field, bool descending, int64_t limit, Frame *out) {
    int found = 0;
    for (int i = 0; i < count; ++i) {
        int64_t value = srch_field_value(&frames[i], field);
        if (value >= low && value <= high) {
            out[found++] = frames[i];
        }
    }
    for (int i = 1; i < found; ++i) {
        Frame key = out[i];
        int j = i - 1;
        while (j >= 0 && frame_before(&key, &out[j], sort_field, descending)) {
            out[j + 1] = out[j];
            --j;
        }
        out[j + 1] = key;
    }
    if (limit > 0 && (int64_t)found > limit) {
        found = (int)limit;
    }
    return found;
}

static bool project_before(const Project *left, const Project *right) {
    if (left->quality != right->quality) {
        return left->quality > right->quality;
    }
    if (left->pixels != right->pixels) {
        return left->pixels > right->pixels;
    }
    return strcmp(left->id, right->id) < 0;
}

int srch_ranking(const Project *projects, int count, Project *out) {
    for (int i = 0; i < count; ++i) {
        out[i] = projects[i];
    }
    for (int i = 1; i < count; ++i) {
        Project key = out[i];
        int j = i - 1;
        while (j >= 0 && project_before(&key, &out[j])) {
            out[j + 1] = out[j];
            --j;
        }
        out[j + 1] = key;
    }
    return count;
}

int srch_rank_of(const Project *projects, int count, const char *id) {
    Project ordered[P387_MAX_PROJECTS];
    int total = srch_ranking(projects, count, ordered);
    for (int i = 0; i < total; ++i) {
        if (strcmp(ordered[i].id, id) == 0) {
            return i + 1;
        }
    }
    return 0;
}

const Project *srch_best(const Project *projects, int count) {
    if (count <= 0) {
        return NULL;
    }
    const Project *best = &projects[0];
    for (int i = 1; i < count; ++i) {
        if (project_before(&projects[i], best)) {
            best = &projects[i];
        }
    }
    return best;
}

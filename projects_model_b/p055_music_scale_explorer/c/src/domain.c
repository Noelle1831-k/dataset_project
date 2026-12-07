#include "common.h"

StatusCode dom_make_scale(const char *id, const char *name, int root,
                          int rating, const int *steps, int step_count,
                          Scale *out) {
    if (step_count < 3 || step_count > MAX_STEPS) {
        return ST_BAD_RANGE;
    }
    memset(out, 0, sizeof(*out));
    strcpy(out->id, id);
    strcpy(out->name, name);
    out->root = root;
    out->rating = rating;
    out->step_count = step_count;
    for (int index = 0; index < step_count; index++) {
        out->steps[index] = steps[index];
    }
    return ST_OK;
}

void dom_copy_scale(Scale *dest, const Scale *source) {
    *dest = *source;
}

int dom_span(const Scale *scale) {
    int total = 0;
    for (int index = 0; index < scale->step_count; index++) {
        total += scale->steps[index];
    }
    return total;
}

int dom_degrees(const Scale *scale) {
    return scale->step_count;
}

int dom_unique_count(const Scale *scale) {
    bool seen[12] = {false, false, false, false, false, false,
                     false, false, false, false, false, false};
    int cursor = scale->root;
    for (int index = 0; index < scale->step_count; index++) {
        int pitch = cursor % 12;
        if (pitch < 0) {
            pitch += 12;
        }
        seen[pitch] = true;
        cursor += scale->steps[index];
    }
    int total = 0;
    for (int index = 0; index < 12; index++) {
        if (seen[index]) {
            total++;
        }
    }
    return total;
}

void dom_pattern_text(const Scale *scale, char *buffer, size_t size) {
    size_t used = 0;
    buffer[0] = '\0';
    for (int index = 0; index < scale->step_count; index++) {
        int written = snprintf(buffer + used, size - used, "%s%d",
                               index == 0 ? "" : ",", scale->steps[index]);
        if (written < 0 || (size_t)written >= size - used) {
            return;
        }
        used += (size_t)written;
    }
}

void dom_pitches_text(const Scale *scale, char *buffer, size_t size) {
    size_t used = 0;
    int cursor = scale->root;
    buffer[0] = '\0';
    for (int index = 0; index < scale->step_count; index++) {
        int pitch = cursor % 12;
        if (pitch < 0) {
            pitch += 12;
        }
        int written = snprintf(buffer + used, size - used, "%s%d",
                               index == 0 ? "" : ",", pitch);
        if (written < 0 || (size_t)written >= size - used) {
            return;
        }
        used += (size_t)written;
        cursor += scale->steps[index];
    }
}

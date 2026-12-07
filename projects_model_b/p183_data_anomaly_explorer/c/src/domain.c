#include "common.h"

StatusCode dom_build(Dataset *out, const char *ident, const char *name,
                     const int64_t *values, int count, int sensitivity) {
    if (ident == NULL || name == NULL || ident[0] == '\0' || name[0] == '\0') {
        return ST_BAD_ARG;
    }
    if (count < 1 || count > MAX_POINTS) return ST_BAD_ARG;
    for (int index = 0; index < count; index++) {
        if (values[index] < 0 || values[index] > 1000000) return ST_BAD_ARG;
    }
    if (sensitivity < 1 || sensitivity > 100) return ST_BAD_ARG;
    memset(out, 0, sizeof(*out));
    memcpy(out->id, ident, strlen(ident) + 1);
    memcpy(out->name, name, strlen(name) + 1);
    memcpy(out->values, values, sizeof(int64_t) * (size_t)count);
    out->n = count;
    out->sensitivity = sensitivity;
    return ST_OK;
}

void dom_clone(Dataset *out, const Dataset *source) {
    memcpy(out, source, sizeof(*out));
}

int dom_threshold(int sensitivity) {
    return SCORE_CAP / sensitivity;
}

const char *dom_classify(int score, int sensitivity) {
    return score >= dom_threshold(sensitivity) ? "ANOMALOUS" : "NORMAL";
}

#include "common.h"

StatusCode dom_parse_mode(const char *text, Mode *out) {
    if (strcmp(text, "NOTE") == 0) {
        *out = MODE_NOTE;
        return ST_OK;
    }
    if (strcmp(text, "INTERVAL") == 0) {
        *out = MODE_INTERVAL;
        return ST_OK;
    }
    return ST_BAD_ARG;
}

const char *dom_mode_label(Mode mode) {
    if (mode == MODE_INTERVAL) {
        return "INTERVAL";
    }
    return "NOTE";
}

int64_t dom_signature(const char *eid) {
    int64_t total = 0;
    size_t length = strlen(eid);
    for (size_t index = 0; index < length; index++) {
        total += (int64_t)(index + 1) * (int64_t)eid[index];
    }
    return total;
}

Exercise dom_build_exercise(const char *eid, Mode mode, int64_t level, int64_t seed) {
    Exercise ex;
    memset(&ex, 0, sizeof(ex));
    snprintf(ex.id, sizeof(ex.id), "%s", eid);
    ex.mode = mode;
    ex.level = level;
    ex.seed = seed;
    ex.signature = dom_signature(eid);
    return ex;
}

int64_t dom_expected_answer(const Exercise *ex, int64_t q) {
    int64_t base = ex->signature + ex->seed;
    if (ex->mode == MODE_NOTE) {
        return ((base + (q + 1) * 7 + ex->level * 5) % 12) + 1;
    }
    return ((base + (q + 1) * 5 + ex->level * 3) % 12) + 1;
}

int64_t dom_accuracy_bp(int64_t correct, int64_t attempts) {
    if (attempts <= 0) {
        return 0;
    }
    return (10000 * correct) / attempts;
}

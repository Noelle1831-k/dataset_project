#include "common.h"

static int field_error(const char *name, int64_t value, int64_t lo, int64_t hi,
                       char *error, size_t cap) {
    if (value < lo || value > hi) {
        (void)snprintf(error, cap, "range %s", name);
        return 0;
    }
    return 1;
}

static int word_error(const char *raw, const char *name, size_t limit, char *error,
                      size_t cap) {
    if (raw == NULL || *raw == '\0' || strlen(raw) > limit) {
        (void)snprintf(error, cap, "word %s", name);
        return 0;
    }
    for (const char *p = raw; *p != '\0'; ++p) {
        unsigned char ch = (unsigned char)*p;
        if (ch >= 128 || !isalnum(ch)) {
            (void)snprintf(error, cap, "word %s", name);
            return 0;
        }
    }
    return 1;
}

int dom_check(const Task *task, char *error, size_t cap) {
    error[0] = '\0';
    if (!field_error("pri", task->pri, 1, 5, error, cap)) {
        return 0;
    }
    if (!field_error("dur", task->dur, 5, 480, error, cap)) {
        return 0;
    }
    if (!field_error("due", task->due, 0, 365, error, cap)) {
        return 0;
    }
    if (!word_error(task->tid, "id", 16, error, cap)) {
        return 0;
    }
    if (!word_error(task->tag, "tag", 12, error, cap)) {
        return 0;
    }
    return 1;
}

int64_t dom_score(const Task *task) {
    int64_t urgency = task->due < 50 ? (50 - task->due) * 4 : 0;
    int64_t compact = task->dur < 60 ? 60 - task->dur : 0;
    return task->pri * 200 + urgency + compact;
}

const char *dom_band(const Task *task) {
    if (task->due <= 0) {
        return "NOW";
    }
    if (task->due <= 3) {
        return "SOON";
    }
    if (task->due <= 10) {
        return "NEAR";
    }
    return "LATER";
}

int dom_compare(const void *left, const void *right) {
    const Task *a = (const Task *)left;
    const Task *b = (const Task *)right;
    int64_t score_a = dom_score(a);
    int64_t score_b = dom_score(b);
    if (score_a != score_b) {
        return score_a > score_b ? -1 : 1;
    }
    if (a->due != b->due) {
        return a->due < b->due ? -1 : 1;
    }
    if (a->dur != b->dur) {
        return a->dur < b->dur ? -1 : 1;
    }
    return strcmp(a->tid, b->tid);
}

void dom_count_bands(const Task *tasks, int count, int64_t bands[4]) {
    for (int i = 0; i < 4; ++i) {
        bands[i] = 0;
    }
    for (int i = 0; i < count; ++i) {
        const char *band = dom_band(&tasks[i]);
        if (strcmp(band, "NOW") == 0) {
            bands[0] += 1;
        } else if (strcmp(band, "SOON") == 0) {
            bands[1] += 1;
        } else if (strcmp(band, "NEAR") == 0) {
            bands[2] += 1;
        } else {
            bands[3] += 1;
        }
    }
}

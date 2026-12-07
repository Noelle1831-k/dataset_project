#include "common.h"

static const size_t MAX_SNAPSHOTS = 256;

void jrn_init(Journal *journal) {
    journal->frames = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_clear(Journal *journal) {
    journal->count = 0;
}

size_t jrn_depth(const Journal *journal) {
    return journal->count;
}

bool jrn_record(Journal *journal, const Registry *registry) {
    if (journal->count == journal->capacity) {
        size_t next = journal->capacity == 0 ? 16 : journal->capacity * 2;
        if (next > MAX_SNAPSHOTS) next = MAX_SNAPSHOTS;
        if (next <= journal->capacity) return false;
        Registry *frames = (Registry *)realloc(
            journal->frames, next * sizeof(Registry));
        if (frames == NULL) return false;
        journal->frames = frames;
        journal->capacity = next;
    }
    journal->frames[journal->count] = *registry;
    journal->count += 1;
    if (journal->count > MAX_SNAPSHOTS) {
        memmove(&journal->frames[0], &journal->frames[1],
                (journal->count - 1) * sizeof(Registry));
        journal->count -= 1;
    }
    return true;
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps,
                        int64_t *restored) {
    if (steps < 1 || steps > 12) return ST_BAD_ARG;
    if ((size_t)steps > journal->count) return ST_NOT_FOUND;
    int64_t count = 0;
    while (count < steps) {
        journal->count -= 1;
        reg_restore(registry, &journal->frames[journal->count]);
        count += 1;
    }
    *restored = count;
    return ST_OK;
}

int64_t jrn_usage(const Journal *journal) {
    int64_t total = 0;
    for (size_t i = 0; i < journal->count; ++i) {
        if (journal->frames[i].initialized) total += 1;
    }
    return total;
}

void jrn_dispose(Journal *journal) {
    free(journal->frames);
    journal->frames = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

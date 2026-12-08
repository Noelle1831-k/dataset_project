#include "common.h"

static StatusCode reserve_frames(Journal *journal, size_t need) {
    if (need <= journal->capacity) {
        return ST_OK;
    }
    size_t capacity = journal->capacity == 0 ? 8 : journal->capacity;
    while (capacity < need) {
        capacity *= 2;
    }
    Frame *frames = realloc(journal->frames, capacity * sizeof(Frame));
    if (frames == NULL) {
        return ST_RANGE;
    }
    journal->frames = frames;
    journal->capacity = capacity;
    return ST_OK;
}

StatusCode jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
    return ST_OK;
}

static void free_after(Journal *journal, size_t first) {
    for (size_t i = first; i < journal->count; ++i) {
        free(journal->frames[i].racers);
        journal->frames[i].racers = NULL;
    }
}

void jrn_free(Journal *journal) {
    free_after(journal, 0);
    free(journal->frames);
    memset(journal, 0, sizeof(*journal));
}

void jrn_clear(Journal *journal) {
    free_after(journal, 0);
    journal->count = 0;
}

StatusCode jrn_record(Journal *journal, const Racer *racers, size_t count, int64_t tick) {
    StatusCode status = reserve_frames(journal, journal->count + 1);
    if (status != ST_OK) {
        return status;
    }
    Racer *copy = NULL;
    if (count > 0) {
        copy = malloc(count * sizeof(Racer));
        if (copy == NULL) {
            return ST_RANGE;
        }
        memcpy(copy, racers, count * sizeof(Racer));
    }
    Frame *frame = &journal->frames[journal->count];
    frame->racers = copy;
    frame->count = count;
    frame->tick = tick;
    journal->count += 1;
    return ST_OK;
}

size_t jrn_size(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_restore(Journal *journal, size_t steps, Frame *out) {
    if (steps == 0 || steps > journal->count) {
        return ST_RANGE;
    }
    size_t index = journal->count - steps;
    *out = journal->frames[index];
    journal->frames[index].racers = NULL;
    free_after(journal, index + 1);
    journal->count = index;
    return ST_OK;
}

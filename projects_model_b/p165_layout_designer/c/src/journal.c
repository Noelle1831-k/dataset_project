#include "common.h"

void jrn_init(Journal *journal) {
    journal->frames = NULL;
    journal->len = 0;
    journal->cap = 0;
}

void jrn_free(Journal *journal) {
    size_t index;
    for (index = 0; index < journal->len; ++index) {
        list_free(&journal->frames[index].state);
    }
    free(journal->frames);
    jrn_init(journal);
}

static bool jrn_grow(Journal *journal, size_t needed) {
    Frame *frames;
    size_t capacity;
    if (needed <= journal->cap) {
        return true;
    }
    capacity = journal->cap == 0 ? 8 : journal->cap * 2;
    while (capacity < needed) {
        capacity *= 2;
    }
    frames = (Frame *)realloc(journal->frames, capacity * sizeof(Frame));
    if (frames == NULL) {
        return false;
    }
    journal->frames = frames;
    journal->cap = capacity;
    return true;
}

StatusCode jrn_record(Journal *journal, const char *label, const Registry *registry) {
    Frame *frame;
    if (journal->len == 0) {
        if (!jrn_grow(journal, 1)) {
            return ST_BAD_ARG;
        }
        snprintf(journal->frames[0].label, sizeof(journal->frames[0].label), "init");
        if (reg_snapshot(registry, &journal->frames[0].state) != ST_OK) {
            return ST_BAD_ARG;
        }
        journal->len = 1;
    }
    if (!jrn_grow(journal, journal->len + 1)) {
        return ST_BAD_ARG;
    }
    frame = &journal->frames[journal->len];
    snprintf(frame->label, sizeof(frame->label), "%s", label);
    frame->state.items = NULL;
    frame->state.count = 0;
    if (reg_snapshot(registry, &frame->state) != ST_OK) {
        return ST_BAD_ARG;
    }
    journal->len += 1;
    return ST_OK;
}

size_t jrn_depth(const Journal *journal) {
    return journal->len == 0 ? 0 : journal->len - 1;
}

int jrn_rollback(Journal *journal, i64 steps, Registry *registry) {
    size_t target;
    size_t index;
    if (steps < 1 || journal->len == 0 || (size_t)steps > jrn_depth(journal)) {
        return 0;
    }
    target = journal->len - 1 - (size_t)steps;
    reg_restore(registry, &journal->frames[target].state);
    for (index = target + 1; index < journal->len; ++index) {
        list_free(&journal->frames[index].state);
    }
    journal->len = target + 1;
    return (int)steps;
}

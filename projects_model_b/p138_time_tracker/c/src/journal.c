#include "common.h"

void jrn_init(Journal *jrn) {
    jrn->entries = NULL;
    jrn->count = 0;
    jrn->capacity = 0;
}

static void jrn_release_snapshot(Snapshot *snapshot) {
    free(snapshot->items);
    snapshot->items = NULL;
    snapshot->count = 0;
}

bool jrn_record(Journal *jrn, const Registry *reg) {
    if (jrn->count >= MAX_JOURNAL) {
        jrn_release_snapshot(&jrn->entries[0]);
        if (jrn->count > 1) {
            memmove(&jrn->entries[0], &jrn->entries[1],
                    sizeof(Snapshot) * (size_t)(jrn->count - 1));
        }
        --jrn->count;
    }
    if (jrn->count >= jrn->capacity) {
        int next = jrn->capacity == 0 ? 16 : jrn->capacity * 2;
        if (next > MAX_JOURNAL) {
            next = MAX_JOURNAL;
        }
        Snapshot *grown = (Snapshot *)realloc(
            jrn->entries, sizeof(Snapshot) * (size_t)next);
        if (grown == NULL) {
            return false;
        }
        jrn->entries = grown;
        jrn->capacity = next;
    }
    Task *copy = NULL;
    if (reg->count > 0) {
        size_t bytes = sizeof(Task) * (size_t)reg->count;
        copy = (Task *)malloc(bytes);
        if (copy == NULL) {
            return false;
        }
        memcpy(copy, reg->items, bytes);
    }
    jrn->entries[jrn->count].items = copy;
    jrn->entries[jrn->count].count = reg->count;
    ++jrn->count;
    return true;
}

void jrn_rewind(Journal *jrn, int requested, RewindResult *out) {
    memset(out, 0, sizeof(*out));
    int applied = requested < jrn->count ? requested : jrn->count;
    if (applied <= 0) {
        return;
    }
    int target_index = jrn->count - applied;
    out->target = jrn->entries[target_index].items;
    out->target_count = jrn->entries[target_index].count;
    out->has_target = true;
    out->applied = applied;
    jrn->entries[target_index].items = NULL;
    for (int i = target_index + 1; i < jrn->count; ++i) {
        jrn_release_snapshot(&jrn->entries[i]);
    }
    jrn->count = target_index;
}

int jrn_size(const Journal *jrn) {
    return jrn->count;
}

void jrn_free(Journal *jrn) {
    for (int i = 0; i < jrn->count; ++i) {
        jrn_release_snapshot(&jrn->entries[i]);
    }
    free(jrn->entries);
    jrn_init(jrn);
}

#include "common.h"

static void snapshot_clear(Snapshot *snapshot) {
    free(snapshot->frames);
    free(snapshot->projects);
    snapshot->frames = NULL;
    snapshot->projects = NULL;
    snapshot->frame_count = 0;
    snapshot->project_count = 0;
}

static bool snapshot_copy(Snapshot *snapshot, Registry *registry) {
    snapshot->frames = NULL;
    snapshot->projects = NULL;
    snapshot->frame_count = registry->frame_count;
    snapshot->project_count = registry->project_count;
    if (registry->frame_count > 0) {
        size_t bytes = (size_t)registry->frame_count * sizeof(Frame);
        snapshot->frames = (Frame *)malloc(bytes);
        if (snapshot->frames == NULL) {
            return false;
        }
        memcpy(snapshot->frames, registry->frames, bytes);
    }
    if (registry->project_count > 0) {
        size_t bytes = (size_t)registry->project_count * sizeof(Project);
        snapshot->projects = (Project *)malloc(bytes);
        if (snapshot->projects == NULL) {
            free(snapshot->frames);
            snapshot->frames = NULL;
            return false;
        }
        memcpy(snapshot->projects, registry->projects, bytes);
    }
    return true;
}

StatusCode jrn_init(Journal *journal, Registry *registry) {
    journal->registry = registry;
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 8;
    journal->replays = 0;
    journal->entries = (Snapshot *)calloc((size_t)journal->capacity, sizeof(Snapshot));
    if (journal->entries == NULL) {
        journal->capacity = 0;
        return ST_LIMIT;
    }
    if (!snapshot_copy(&journal->entries[0], registry)) {
        free(journal->entries);
        journal->entries = NULL;
        journal->capacity = 0;
        return ST_LIMIT;
    }
    journal->count = 1;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    for (int i = 0; i < journal->count; ++i) {
        snapshot_clear(&journal->entries[i]);
    }
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

int jrn_depth(const Journal *journal) {
    return journal->count - 1;
}

StatusCode jrn_record(Journal *journal) {
    if (journal->count >= journal->capacity) {
        int next = journal->capacity * 2;
        Snapshot *grown = (Snapshot *)realloc(journal->entries, (size_t)next * sizeof(Snapshot));
        if (grown == NULL) {
            return ST_LIMIT;
        }
        journal->entries = grown;
        journal->capacity = next;
    }
    Snapshot *slot = &journal->entries[journal->count];
    if (!snapshot_copy(slot, journal->registry)) {
        return ST_LIMIT;
    }
    journal->count++;
    return ST_OK;
}

StatusCode jrn_rollback(Journal *journal, int64_t steps) {
    if (steps < 1) {
        return ST_BAD_ARG;
    }
    if (steps > (int64_t)jrn_depth(journal)) {
        return ST_NO_HISTORY;
    }
    for (int64_t i = 0; i < steps; ++i) {
        journal->count--;
        snapshot_clear(&journal->entries[journal->count]);
    }
    journal->replays++;
    reg_restore(journal->registry, &journal->entries[journal->count - 1]);
    return ST_OK;
}

void jrn_describe(const Journal *journal, int64_t steps, char *out, size_t capacity) {
    snprintf(out, capacity,
             "OK ROLLBACK steps=%" PRId64 " depth=%d frames=%d projects=%d",
             steps, jrn_depth(journal), reg_frame_count(journal->registry),
             reg_project_count(journal->registry));
}

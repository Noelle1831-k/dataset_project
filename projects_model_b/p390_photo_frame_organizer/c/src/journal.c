#include "common.h"

void jrn_init(JournalLog *journal) {
    journal->count = 1;
    journal->capacity = 8;
    journal->snapshots = (Snapshot *)calloc(journal->capacity, sizeof(Snapshot));
    if (journal->snapshots == NULL) {
        journal->count = 0;
        journal->capacity = 0;
        return;
    }
    journal->snapshots[0].frames = NULL;
    journal->snapshots[0].count = 0;
    snprintf(journal->snapshots[0].kind, sizeof(journal->snapshots[0].kind), "%s", "init");
}

void jrn_free(JournalLog *journal) {
    for (size_t index = 0; index < journal->count; ++index) {
        free(journal->snapshots[index].frames);
    }
    free(journal->snapshots);
    journal->snapshots = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

int64_t jrn_version(const JournalLog *journal) {
    return journal->count == 0 ? 0 : (int64_t)journal->count - 1;
}

bool jrn_record(JournalLog *journal, Registry *registry, const char *kind,
                int64_t *version) {
    if (journal->count == 0) return false;
    if (journal->count == journal->capacity) {
        size_t next = journal->capacity * 2;
        Snapshot *grown = (Snapshot *)realloc(journal->snapshots, next * sizeof(Snapshot));
        if (grown == NULL) return false;
        journal->snapshots = grown;
        journal->capacity = next;
    }
    size_t frame_count = 0;
    Frame *frames = reg_snapshot(registry, &frame_count);
    if (frame_count > 0 && frames == NULL) return false;
    Snapshot *slot = &journal->snapshots[journal->count];
    slot->frames = frames;
    slot->count = frame_count;
    snprintf(slot->kind, sizeof(slot->kind), "%s", kind);
    journal->count += 1;
    *version = jrn_version(journal);
    return true;
}

const Snapshot *jrn_read(const JournalLog *journal, int64_t version) {
    if (version < 0 || version >= (int64_t)journal->count) return NULL;
    return &journal->snapshots[(size_t)version];
}

bool jrn_rollback(JournalLog *journal, Registry *registry, int64_t target,
                  int64_t *version) {
    const Snapshot *snapshot = jrn_read(journal, target);
    if (snapshot == NULL) return false;
    if (!reg_restore(registry, snapshot->frames, snapshot->count)) return false;
    if (target == jrn_version(journal)) {
        *version = target;
        return true;
    }
    return jrn_record(journal, registry, "rollback", version);
}

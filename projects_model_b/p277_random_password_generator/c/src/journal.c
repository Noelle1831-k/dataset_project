#include "common.h"

void jrn_init(JournalLog *log) {
    memset(log, 0, sizeof(*log));
}

StatusCode jrn_record(JournalLog *log, const char *kind, const char *rid,
                      const Recipe *before, int revision_before) {
    if (log->count >= MAX_JOURNAL) {
        return ST_STATE;
    }
    JournalEntry *entry = &log->entries[log->count];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->kind, sizeof(entry->kind), "%s", kind);
    snprintf(entry->rid, sizeof(entry->rid), "%s", rid);
    entry->revision_before = revision_before;
    if (before != NULL) {
        entry->has_before = true;
        dom_copy(&entry->before, before);
    }
    log->count += 1;
    return ST_OK;
}

int jrn_depth(const JournalLog *log) {
    return log->count;
}

bool jrn_can_rollback(const JournalLog *log, int steps) {
    return steps >= 1 && steps <= log->count;
}

JournalEntry *jrn_pop(JournalLog *log) {
    if (log->count <= 0) {
        return NULL;
    }
    log->count -= 1;
    return &log->entries[log->count];
}

const char *jrn_peek_kind(const JournalLog *log) {
    if (log->count <= 0) {
        return NULL;
    }
    return log->entries[log->count - 1].kind;
}

void jrn_clear(JournalLog *log) {
    log->count = 0;
}

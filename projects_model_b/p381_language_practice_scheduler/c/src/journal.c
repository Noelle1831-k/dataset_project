#include "common.h"

static bool jrn_grow(Journal *journal, int extra) {
    if (journal->count + extra <= journal->capacity) {
        return true;
    }
    int next = journal->capacity > 0 ? journal->capacity * 2 : 8;
    while (next < journal->count + extra) {
        next *= 2;
    }
    JrnEntry *entries = (JrnEntry *)realloc(journal->entries,
                                            sizeof(JrnEntry) * (size_t)next);
    if (entries == NULL) {
        return false;
    }
    journal->entries = entries;
    journal->capacity = next;
    return true;
}

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_record_register(Journal *journal, int64_t sid, Err *err) {
    if (!jrn_grow(journal, 1)) {
        err_set(err, "RANGE");
        return ST_BAD_ARG;
    }
    JrnEntry *entry = &journal->entries[journal->count];
    entry->kind = JRN_REGISTER;
    entry->sid = sid;
    entry->has_snapshot = 0;
    memset(&entry->snapshot, 0, sizeof(entry->snapshot));
    journal->count++;
    return ST_OK;
}

StatusCode jrn_record_snapshot(Journal *journal, JrnKind kind,
                               const Session *snapshot, Err *err) {
    if (!jrn_grow(journal, 1)) {
        err_set(err, "RANGE");
        return ST_BAD_ARG;
    }
    JrnEntry *entry = &journal->entries[journal->count];
    entry->kind = kind;
    entry->sid = snapshot->sid;
    entry->has_snapshot = 1;
    entry->snapshot = *snapshot;
    journal->count++;
    return ST_OK;
}

StatusCode jrn_undo(Journal *journal, Registry *registry, int64_t steps,
                    int64_t *undone, Err *err) {
    if (journal->count == 0) {
        err_set(err, "EMPTY");
        return ST_EMPTY;
    }
    if (steps < 0 || steps > (int64_t)journal->count) {
        err_set(err, "RANGE");
        return ST_BAD_ARG;
    }
    int64_t done = 0;
    while (done < steps) {
        journal->count--;
        JrnEntry entry = journal->entries[journal->count];
        if (entry.kind == JRN_REGISTER) {
            if (reg_find(registry, entry.sid) != NULL) {
                reg_remove(registry, entry.sid, err);
            }
        } else if (entry.has_snapshot) {
            reg_restore(registry, &entry.snapshot, err);
        }
        done++;
    }
    *undone = done;
    return ST_OK;
}

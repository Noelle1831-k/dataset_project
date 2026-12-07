#include "common.h"

void jrn_init(Journal *log) {
    memset(log, 0, sizeof(*log));
}

void jrn_free(Journal *log) {
    for (int i = 0; i < log->count; ++i) {
        free(log->items[i].stack);
    }
    free(log->items);
    memset(log, 0, sizeof(*log));
}

JournalEntry *jrn_entry(Journal *log, const char *ident) {
    for (int i = 0; i < log->count; ++i) {
        if (strcmp(log->items[i].ident, ident) == 0) {
            return &log->items[i];
        }
    }
    return NULL;
}

static JournalEntry *jrn_make(Journal *log, const char *ident) {
    JournalEntry *entry;
    if (log->count == log->cap) {
        int next = log->cap == 0 ? 4 : log->cap * 2;
        JournalEntry *items = (JournalEntry *)realloc(log->items,
                                                      sizeof(JournalEntry) * (size_t)next);
        if (items == NULL) {
            return NULL;
        }
        log->items = items;
        log->cap = next;
    }
    entry = &log->items[log->count];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->ident, sizeof(entry->ident), "%s", ident);
    entry->stack = (Snapshot *)calloc(JOURNAL_CAP, sizeof(Snapshot));
    if (entry->stack == NULL) {
        return NULL;
    }
    entry->depth = 0;
    log->count += 1;
    return entry;
}

int jrn_record(Journal *log, const char *ident, const char *kind, const FrameTable *frames) {
    JournalEntry *entry = jrn_entry(log, ident);
    Snapshot *snap;
    if (entry == NULL) {
        entry = jrn_make(log, ident);
        if (entry == NULL) {
            return -1;
        }
    }
    if (entry->depth == JOURNAL_CAP) {
        memmove(&entry->stack[0], &entry->stack[1],
                sizeof(Snapshot) * (size_t)(JOURNAL_CAP - 1));
        entry->depth = JOURNAL_CAP - 1;
    }
    snap = &entry->stack[entry->depth];
    memset(snap, 0, sizeof(*snap));
    snprintf(snap->kind, sizeof(snap->kind), "%s", kind);
    snap->frames = *frames;
    entry->depth += 1;
    return entry->depth;
}

int jrn_undo(Journal *log, const char *ident, Snapshot *out) {
    JournalEntry *entry = jrn_entry(log, ident);
    if (entry == NULL || entry->depth == 0) {
        return 0;
    }
    entry->depth -= 1;
    *out = entry->stack[entry->depth];
    return 1;
}

int jrn_depth(Journal *log, const char *ident) {
    JournalEntry *entry = jrn_entry(log, ident);
    return entry == NULL ? 0 : entry->depth;
}

void jrn_forget(Journal *log, const char *ident) {
    for (int i = 0; i < log->count; ++i) {
        if (strcmp(log->items[i].ident, ident) == 0) {
            free(log->items[i].stack);
            for (int j = i; j + 1 < log->count; ++j) {
                log->items[j] = log->items[j + 1];
            }
            log->count -= 1;
            return;
        }
    }
}

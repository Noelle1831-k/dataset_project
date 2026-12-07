#include "common.h"

void jrn_init(JournalLog *log) {
    memset(log, 0, sizeof(JournalLog));
    log->count = 0;
}

int jrn_depth(const JournalLog *log) {
    return log->count;
}

StatusCode jrn_record_add(JournalLog *log, const Trip *trip) {
    JournalEntry *entry;
    if (log->count >= MAX_JOURNAL) {
        return ST_EMPTY;
    }
    entry = &log->entries[log->count];
    memset(entry, 0, sizeof(JournalEntry));
    lex_copy(entry->kind, sizeof(entry->kind), "ADD");
    entry->id = trip->id;
    entry->has_before = false;
    entry->has_after = true;
    entry->after = *trip;
    log->count += 1;
    return ST_OK;
}

StatusCode jrn_record_patch(JournalLog *log, const Trip *before, const Trip *after) {
    JournalEntry *entry;
    if (log->count >= MAX_JOURNAL) {
        return ST_EMPTY;
    }
    entry = &log->entries[log->count];
    memset(entry, 0, sizeof(JournalEntry));
    lex_copy(entry->kind, sizeof(entry->kind), "PATCH");
    entry->id = before->id;
    entry->has_before = true;
    entry->has_after = true;
    entry->before = *before;
    entry->after = *after;
    log->count += 1;
    return ST_OK;
}

StatusCode jrn_record_del(JournalLog *log, const Trip *trip) {
    JournalEntry *entry;
    if (log->count >= MAX_JOURNAL) {
        return ST_EMPTY;
    }
    entry = &log->entries[log->count];
    memset(entry, 0, sizeof(JournalEntry));
    lex_copy(entry->kind, sizeof(entry->kind), "DEL");
    entry->id = trip->id;
    entry->has_before = true;
    entry->has_after = false;
    entry->before = *trip;
    log->count += 1;
    return ST_OK;
}

bool jrn_pop(JournalLog *log, JournalEntry *out) {
    if (log->count == 0) {
        return false;
    }
    *out = log->entries[log->count - 1];
    log->count -= 1;
    return true;
}

void jrn_clear(JournalLog *log) {
    log->count = 0;
}

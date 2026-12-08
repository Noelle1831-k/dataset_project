#include "common.h"

static JournalEntry *entry_find(Journal *log, const char *id) {
    int i;
    for (i = 0; i < log->count; ++i) {
        if (strcmp(log->entries[i].id, id) == 0) return &log->entries[i];
    }
    return NULL;
}

int jrn_reset(Journal *log, const char *id, Snapshot snap) {
    JournalEntry *entry = entry_find(log, id);
    if (entry == NULL) {
        if (log->count >= MAX_STRATS) { lex_fail("RANGE"); return 0; }
        entry = &log->entries[log->count++];
        snprintf(entry->id, sizeof(entry->id), "%s", id);
    }
    entry->stack[0] = snap;
    entry->top = 0;
    return 1;
}

int jrn_record(Journal *log, const char *id, Snapshot snap) {
    JournalEntry *entry = entry_find(log, id);
    if (entry == NULL || entry->top + 1 >= MAX_STACK) { lex_fail("RANGE"); return 0; }
    entry->top += 1;
    entry->stack[entry->top] = snap;
    return 1;
}

Snapshot jrn_undo(Journal *log, const char *id, int count) {
    JournalEntry *entry = entry_find(log, id);
    int i;
    if (entry == NULL) { Snapshot empty = {0, 0, 0, 0}; return empty; }
    for (i = 0; i < count; ++i) entry->top -= 1;
    return entry->stack[entry->top];
}

int jrn_turns(const Journal *log, const char *id) {
    int i;
    for (i = 0; i < log->count; ++i) {
        if (strcmp(log->entries[i].id, id) == 0) return log->entries[i].top;
    }
    return 0;
}

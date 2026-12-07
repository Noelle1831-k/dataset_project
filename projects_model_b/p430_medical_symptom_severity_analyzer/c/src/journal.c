#include "common.h"
void jrn_init(Journal *jrn) {
    jrn->capacity = 8;
    jrn->count = 0;
    jrn->items = (JournalEntry *)malloc(sizeof(JournalEntry) * (size_t)jrn->capacity);
    if (jrn->items == NULL) jrn->capacity = 0;
}
void jrn_free(Journal *jrn) { free(jrn->items); jrn->items = NULL; jrn->count = 0; jrn->capacity = 0; }
void jrn_record(Journal *jrn, int kind, const char *rid, const Record *before) {
    if (jrn->count == jrn->capacity) {
        int next = jrn->capacity == 0 ? 8 : jrn->capacity * 2;
        JournalEntry *grown = (JournalEntry *)realloc(jrn->items, sizeof(JournalEntry) * (size_t)next);
        if (grown == NULL) return;
        jrn->items = grown;
        jrn->capacity = next;
    }
    JournalEntry *entry = &jrn->items[jrn->count++];
    entry->kind = kind;
    memcpy(entry->rid, rid, strlen(rid) + 1);
    entry->has_before = before != NULL;
    if (before != NULL) entry->before = dom_clone(before);
}
int64_t jrn_undo(Journal *jrn, Registry *reg, int64_t steps) {
    int64_t undone = 0;
    while (jrn->count > 0 && undone < steps) {
        JournalEntry entry = jrn->items[--jrn->count];
        if (entry.kind == 1) reg_remove(reg, entry.rid);
        else if (entry.has_before) reg_replace(reg, &entry.before);
        undone += 1;
    }
    return undone;
}

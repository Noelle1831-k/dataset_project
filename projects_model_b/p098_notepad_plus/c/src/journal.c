#include "common.h"

static JournalEntry *entry_find(JournalLog *journal, const char *doc_id)
{
    for (int index = 0; index < journal->count; index += 1) {
        if (journal->entries[index].doc_id[0] != '\0' &&
            strcmp(journal->entries[index].doc_id, doc_id) == 0) {
            return &journal->entries[index];
        }
    }
    return NULL;
}

static JournalEntry *entry_get(JournalLog *journal, const char *doc_id)
{
    JournalEntry *entry = entry_find(journal, doc_id);
    if (entry != NULL) {
        return entry;
    }
    if (journal->count >= REG_CAP) {
        return NULL;
    }
    entry = &journal->entries[journal->count];
    journal->count += 1;
    snprintf(entry->doc_id, sizeof(entry->doc_id), "%s", doc_id);
    entry->items = NULL;
    entry->count = 0;
    entry->capacity = 0;
    return entry;
}

void jrn_record(JournalLog *journal, const Document *doc, const char *action)
{
    JournalEntry *entry = entry_get(journal, doc->id);
    Snapshot *grown;
    int next;
    if (entry == NULL) {
        return;
    }
    if (entry->count >= entry->capacity) {
        next = entry->capacity == 0 ? 4 : entry->capacity * 2;
        grown = (Snapshot *)realloc(entry->items, (size_t)next * sizeof(Snapshot));
        if (grown == NULL) {
            return;
        }
        entry->items = grown;
        entry->capacity = next;
    }
    Snapshot *snapshot = &entry->items[entry->count];
    snprintf(snapshot->text, sizeof(snapshot->text), "%s", doc->text);
    snapshot->revision = doc->revision;
    snapshot->status = doc->status;
    snprintf(snapshot->action, sizeof(snapshot->action), "%s", action);
    entry->count += 1;
}

int jrn_history(const JournalLog *journal, const char *doc_id)
{
    for (int index = 0; index < journal->count; index += 1) {
        const JournalEntry *entry = &journal->entries[index];
        if (entry->doc_id[0] != '\0' && strcmp(entry->doc_id, doc_id) == 0) {
            return entry->count;
        }
    }
    return 0;
}

int jrn_undo(JournalLog *journal, Document *doc, int64_t steps)
{
    JournalEntry *entry = entry_find(journal, doc->id);
    if (entry == NULL || (int64_t)entry->count < steps) {
        return 0;
    }
    for (int64_t index = 0; index < steps; index += 1) {
        Snapshot *snapshot = &entry->items[entry->count - 1];
        entry->count -= 1;
        snprintf(doc->text, sizeof(doc->text), "%s", snapshot->text);
        doc->revision = snapshot->revision;
        doc->status = snapshot->status;
    }
    return (int)steps;
}

void jrn_discard(JournalLog *journal, const char *doc_id)
{
    JournalEntry *entry = entry_find(journal, doc_id);
    if (entry == NULL) {
        return;
    }
    free(entry->items);
    entry->items = NULL;
    entry->count = 0;
    entry->capacity = 0;
    entry->doc_id[0] = '\0';
}

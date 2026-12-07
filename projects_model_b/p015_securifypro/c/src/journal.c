#include "common.h"

void jrn_init(JournalLog *journal)
{
    memset(journal, 0, sizeof(*journal));
}

bool jrn_record(JournalLog *journal, const char *operation,
                const char *asset_id, bool has_before, const Asset *before)
{
    JournalEntry *entry;
    if (journal->count >= MAX_JOURNAL) {
        return false;
    }
    entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    strcpy(entry->operation, operation);
    strcpy(entry->asset_id, asset_id);
    entry->has_before = has_before;
    if (has_before && before != NULL) {
        entry->before = *before;
    }
    journal->count += 1;
    return true;
}

bool jrn_pop(JournalLog *journal, JournalEntry *out)
{
    if (journal->count <= 0) {
        return false;
    }
    journal->count -= 1;
    *out = journal->entries[journal->count];
    return true;
}

int jrn_size(const JournalLog *journal)
{
    return journal->count;
}

bool jrn_empty(const JournalLog *journal)
{
    return journal->count == 0;
}

const char *jrn_last_operation(const JournalLog *journal)
{
    if (journal->count == 0) {
        return NULL;
    }
    return journal->entries[journal->count - 1].operation;
}

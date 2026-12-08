#include "common.h"

void jrn_init(JournalLog *journal) {
    journal->depth = 0;
}

bool jrn_record(JournalLog *journal, OpKind kind, const char *file_id,
                const FileRecord *before, bool has_before) {
    if (journal->depth >= JOURNAL_CAPACITY) {
        return false;
    }
    JournalEntry *entry = &journal->entries[journal->depth];
    memset(entry, 0, sizeof(*entry));
    entry->kind = kind;
    text_copy(entry->file_id, sizeof(entry->file_id), file_id);
    if (has_before) {
        entry->before = *before;
    }
    entry->has_before = has_before;
    journal->depth++;
    return true;
}

int jrn_depth(const JournalLog *journal) {
    return journal->depth;
}

int jrn_undo(JournalLog *journal, Registry *registry, int count) {
    int reverted = 0;
    while (reverted < count && journal->depth > 0) {
        journal->depth--;
        JournalEntry entry = journal->entries[journal->depth];
        if (entry.kind == OP_REGISTER) {
            reg_remove(registry, entry.file_id);
        } else if (entry.has_before) {
            reg_update(registry, &entry.before);
        }
        reverted++;
    }
    return reverted;
}

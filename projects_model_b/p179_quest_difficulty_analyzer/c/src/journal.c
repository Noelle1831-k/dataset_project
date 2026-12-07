#include "common.h"

void jrn_init(JournalLog *journal) {
    journal->count = 0;
}

bool jrn_record(JournalLog *journal, JournalKind kind, const Quest *before,
                const Quest *after) {
    JournalEntry *entry;
    if (before == NULL && after == NULL) {
        return false;
    }
    if (journal->count >= QUEST_HISTORY_MAX) {
        memmove(&journal->items[0], &journal->items[1],
                (journal->count - 1) * sizeof(JournalEntry));
        journal->count -= 1;
    }
    entry = &journal->items[journal->count];
    memset(entry, 0, sizeof(*entry));
    entry->kind = kind;
    if (before != NULL) {
        entry->has_before = true;
        entry->before = *before;
    }
    if (after != NULL) {
        entry->has_after = true;
        entry->after = *after;
    }
    if (after != NULL) {
        snprintf(entry->qid, sizeof(entry->qid), "%s", after->qid);
    } else {
        snprintf(entry->qid, sizeof(entry->qid), "%s", before->qid);
    }
    journal->count += 1;
    return true;
}

size_t jrn_available(const JournalLog *journal) {
    return journal->count;
}

bool jrn_undo(JournalLog *journal, Registry *registry) {
    JournalEntry entry;
    if (journal->count == 0) {
        return false;
    }
    journal->count -= 1;
    entry = journal->items[journal->count];
    if (!entry.has_before) {
        return reg_remove(registry, entry.qid);
    }
    return reg_put(registry, &entry.before);
}

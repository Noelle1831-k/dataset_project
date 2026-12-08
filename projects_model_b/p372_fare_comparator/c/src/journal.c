#include "common.h"

void jrn_provider(Journal *journal, int index) {
    JEntry *entry;
    if (journal->count >= MAX_JOURNAL) {
        return;
    }
    entry = &journal->entries[journal->count];
    entry->kind = 1;
    entry->index = index;
    entry->old_discount = 0;
    entry->old_count = 0;
    journal->count += 1;
}

void jrn_discount(Journal *journal, int index, int64_t old_discount) {
    JEntry *entry;
    if (journal->count >= MAX_JOURNAL) {
        return;
    }
    entry = &journal->entries[journal->count];
    entry->kind = 2;
    entry->index = index;
    entry->old_discount = old_discount;
    entry->old_count = 0;
    journal->count += 1;
}

void jrn_quotes(Journal *journal, int old_count) {
    JEntry *entry;
    if (journal->count >= MAX_JOURNAL) {
        return;
    }
    entry = &journal->entries[journal->count];
    entry->kind = 3;
    entry->index = 0;
    entry->old_discount = 0;
    entry->old_count = old_count;
    journal->count += 1;
}

int jrn_pop(Journal *journal, JEntry *entry) {
    if (journal->count <= 0) {
        return 0;
    }
    journal->count -= 1;
    *entry = journal->entries[journal->count];
    return 1;
}

int jrn_count(const Journal *journal) {
    return journal->count;
}

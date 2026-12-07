#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
    memset(journal->items, 0, sizeof(journal->items));
}

static JournalEntry *jrn_slot(Journal *journal) {
    if (journal->count >= MAX_JOURNAL) {
        journal->count = MAX_JOURNAL - 1;
    }
    JournalEntry *entry = &journal->items[journal->count];
    memset(entry, 0, sizeof(*entry));
    journal->count++;
    return entry;
}

void jrn_register(Journal *journal, const char *ident) {
    JournalEntry *entry = jrn_slot(journal);
    entry->kind = 0;
    memcpy(entry->ident, ident, strlen(ident) + 1);
}

void jrn_update(Journal *journal, const Experience *before) {
    JournalEntry *entry = jrn_slot(journal);
    entry->kind = 1;
    entry->before = *before;
    memcpy(entry->ident, before->ident, strlen(before->ident) + 1);
}

void jrn_remove(Journal *journal, const Experience *before) {
    JournalEntry *entry = jrn_slot(journal);
    entry->kind = 2;
    entry->before = *before;
    memcpy(entry->ident, before->ident, strlen(before->ident) + 1);
}

void jrn_book(Journal *journal, const char *ident, int64_t guests, int64_t total) {
    JournalEntry *entry = jrn_slot(journal);
    entry->kind = 3;
    entry->guests = guests;
    entry->total = total;
    memcpy(entry->ident, ident, strlen(ident) + 1);
}

void jrn_review(Journal *journal, const char *ident, int64_t rating) {
    JournalEntry *entry = jrn_slot(journal);
    entry->kind = 4;
    entry->rating = rating;
    memcpy(entry->ident, ident, strlen(ident) + 1);
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

static void jrn_revert(Registry *reg, const JournalEntry *entry) {
    if (entry->kind == 0) {
        reg_remove(reg, entry->ident);
        return;
    }
    if (entry->kind == 2) {
        reg_add(reg, &entry->before);
        return;
    }
    Experience *exp = reg_find(reg, entry->ident);
    if (exp == NULL) {
        return;
    }
    if (entry->kind == 1) {
        exp->cost = entry->before.cost;
        exp->slots = entry->before.slots;
        exp->duration = entry->before.duration;
        memcpy(exp->status, entry->before.status, strlen(entry->before.status) + 1);
    } else if (entry->kind == 3) {
        exp->slots += entry->guests;
        exp->revenue -= entry->total;
        exp->bookings -= 1;
    } else if (entry->kind == 4) {
        exp->rating_sum -= entry->rating;
        exp->rating_count -= 1;
    }
}

int jrn_undo(Registry *reg, Journal *journal, int count) {
    if (count < 1 || count > journal->count) {
        return -1;
    }
    int done = 0;
    while (done < count) {
        JournalEntry entry = journal->items[journal->count - 1];
        journal->count--;
        jrn_revert(reg, &entry);
        done++;
    }
    return done;
}

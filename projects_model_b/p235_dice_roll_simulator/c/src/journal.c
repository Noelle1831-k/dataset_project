#include "common.h"

void jrn_init(Journal *journal) {
    journal->depth = 0;
    journal->seq = 0;
}

void jrn_record(Journal *journal, const Roll *roll) {
    JournalEntry *entry = NULL;
    if (journal->depth >= MAX_ROLLS) {
        return;
    }
    entry = &journal->entries[journal->depth];
    journal->seq += 1;
    entry->seq = journal->seq;
    entry->roll_id = roll->id;
    entry->sum = roll->sum;
    journal->depth += 1;
}

int jrn_depth(const Journal *journal) {
    return journal->depth;
}

int jrn_snapshot(const Journal *journal, int64_t *ids, int cap) {
    int count = journal->depth < cap ? journal->depth : cap;
    for (int i = 0; i < count; i++) {
        ids[i] = journal->entries[i].roll_id;
    }
    return count;
}

int jrn_rollback(Journal *journal, int amount, Registry *reg) {
    int removed = 0;
    for (int i = 0; i < amount; i++) {
        if (journal->depth == 0) {
            break;
        }
        journal->depth -= 1;
        reg_remove(reg, journal->entries[journal->depth].roll_id);
        removed += 1;
    }
    return removed;
}

int64_t jrn_last_id(const Journal *journal) {
    if (journal->depth == 0) {
        return 0;
    }
    return journal->entries[journal->depth - 1].roll_id;
}

bool jrn_contains(const Journal *journal, int64_t id) {
    for (int i = 0; i < journal->depth; i++) {
        if (journal->entries[i].roll_id == id) {
            return true;
        }
    }
    return false;
}

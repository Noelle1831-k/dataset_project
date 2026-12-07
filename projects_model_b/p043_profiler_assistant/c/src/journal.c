#include "common.h"

static bool jrn_reserve(Journal *journal, size_t needed) {
    if (needed <= journal->cap) {
        return true;
    }
    size_t capacity = journal->cap == 0 ? 8 : journal->cap * 2;
    while (capacity < needed) {
        capacity *= 2;
    }
    JournalEntry *entries = realloc(journal->entries, capacity * sizeof(JournalEntry));
    if (entries == NULL) {
        return false;
    }
    journal->entries = entries;
    journal->cap = capacity;
    return true;
}

int jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
    return jrn_reserve(journal, 8) ? 0 : -1;
}

void jrn_free(Journal *journal) {
    free(journal->entries);
    memset(journal, 0, sizeof(*journal));
}

static bool jrn_append(Journal *journal, JournalEntry *entry) {
    if (!jrn_reserve(journal, journal->len + 1)) {
        return false;
    }
    journal->entries[journal->len] = *entry;
    journal->len += 1;
    return true;
}

bool jrn_record_register(Journal *journal, const char *id) {
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.is_register = true;
    strncpy(entry.id, id, sizeof(entry.id) - 1);
    return jrn_append(journal, &entry);
}

bool jrn_record_update(Journal *journal, const Profile *before) {
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.before = *before;
    strncpy(entry.id, before->id, sizeof(entry.id) - 1);
    return jrn_append(journal, &entry);
}

bool jrn_record_remove(Journal *journal, const Profile *before) {
    return jrn_record_update(journal, before);
}

int jrn_undo(Journal *journal, Registry *registry, int steps) {
    int undone = 0;
    while (undone < steps && journal->len > 0) {
        JournalEntry entry = journal->entries[journal->len - 1];
        journal->len -= 1;
        if (entry.is_register) {
            reg_force_remove(registry, entry.id);
        } else {
            reg_force_insert(registry, &entry.before);
        }
        undone += 1;
    }
    return undone;
}

size_t jrn_remaining(const Journal *journal) {
    return journal->len;
}

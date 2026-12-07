#include "common.h"

void jrn_init(Journal *jrn) {
    jrn->len = 0;
}

static void jrn_push(Journal *jrn, const JournalEntry *entry) {
    if (jrn->len >= WR_JOURNAL_LIMIT) {
        memmove(&jrn->entries[0], &jrn->entries[1],
                (size_t)(jrn->len - 1) * sizeof(JournalEntry));
        jrn->len--;
    }
    jrn->entries[jrn->len] = *entry;
    jrn->len++;
}

void jrn_record_register(Journal *jrn, int64_t ident) {
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = JRN_REGISTER;
    entry.ident = ident;
    jrn_push(jrn, &entry);
}

void jrn_record_single(Journal *jrn, const Warlord *entity) {
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = JRN_SINGLE;
    entry.first = *entity;
    jrn_push(jrn, &entry);
}

void jrn_record_pair(Journal *jrn, const Warlord *first, const Warlord *second) {
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = JRN_PAIR;
    entry.first = *first;
    entry.second = *second;
    jrn_push(jrn, &entry);
}

int jrn_size(const Journal *jrn) {
    return jrn->len;
}

int jrn_replay(Registry *reg, Journal *jrn, int steps) {
    for (int step = 0; step < steps; step++) {
        JournalEntry entry = jrn->entries[jrn->len - 1];
        jrn->len--;
        if (entry.kind == JRN_REGISTER) {
            reg_remove(reg, entry.ident);
        } else if (entry.kind == JRN_SINGLE) {
            reg_replace(reg, &entry.first);
        } else {
            reg_replace(reg, &entry.first);
            reg_replace(reg, &entry.second);
        }
    }
    return steps;
}

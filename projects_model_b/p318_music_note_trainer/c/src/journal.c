#include "common.h"

void jrn_init(JournalLog *jrn) {
    jrn->count = 0;
}

void jrn_record_create(JournalLog *jrn, const char *eid) {
    if (jrn->count >= JRN_MAX_ENTRIES) {
        return;
    }
    JournalEntry *entry = &jrn->entries[jrn->count];
    memset(entry, 0, sizeof(*entry));
    entry->kind = 1;
    snprintf(entry->eid, sizeof(entry->eid), "%s", eid);
    jrn->count++;
}

void jrn_record_answer(JournalLog *jrn, const char *eid, const Exercise *snapshot, int64_t latency_size) {
    if (jrn->count >= JRN_MAX_ENTRIES) {
        return;
    }
    JournalEntry *entry = &jrn->entries[jrn->count];
    entry->kind = 2;
    snprintf(entry->eid, sizeof(entry->eid), "%s", eid);
    entry->snapshot = *snapshot;
    entry->latency_size = latency_size;
    jrn->count++;
}

int jrn_count(const JournalLog *jrn) {
    return jrn->count;
}

int64_t jrn_replay(JournalLog *jrn, Registry *reg, int64_t steps) {
    int64_t reverted = 0;
    for (int64_t step = 0; step < steps; step++) {
        if (jrn->count <= 0) {
            break;
        }
        jrn->count--;
        JournalEntry *entry = &jrn->entries[jrn->count];
        if (entry->kind == 1) {
            reg_remove(reg, entry->eid);
        } else {
            reg_truncate_latency(reg, entry->latency_size);
            reg_restore(reg, &entry->snapshot);
        }
        reverted++;
    }
    return reverted;
}

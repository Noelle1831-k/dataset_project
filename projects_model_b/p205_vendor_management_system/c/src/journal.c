#include "common.h"

void jrn_init(Journal *jrn, int limit) {
    memset(jrn, 0, sizeof(Journal));
    jrn->limit = limit > 0 ? limit : 1;
}

void jrn_free(Journal *jrn) {
    int index;
    for (index = 0; index < jrn->count; index += 1) {
        snapshot_free(&jrn->entries[index].snap);
    }
    free(jrn->entries);
    jrn->entries = NULL;
    jrn->count = 0;
    jrn->cap = 0;
}

void jrn_record(Journal *jrn, const char *tag, const Registry *reg) {
    JournalEntry entry;
    if (jrn->count >= jrn->limit) {
        snapshot_free(&jrn->entries[0].snap);
        if (jrn->count > 1) {
            memmove(&jrn->entries[0], &jrn->entries[1],
                    sizeof(JournalEntry) * (size_t)(jrn->count - 1));
        }
        jrn->count -= 1;
    }
    if (jrn->count >= jrn->cap) {
        int next_cap = jrn->cap == 0 ? 16 : jrn->cap * 2;
        JournalEntry *next = (JournalEntry *)realloc(jrn->entries,
                                                     sizeof(JournalEntry) * (size_t)next_cap);
        if (next == NULL) {
            return;
        }
        jrn->entries = next;
        jrn->cap = next_cap;
    }
    memset(&entry, 0, sizeof(JournalEntry));
    (void)snprintf(entry.tag, sizeof(entry.tag), "%s", tag);
    reg_snapshot(reg, &entry.snap);
    jrn->entries[jrn->count] = entry;
    jrn->count += 1;
    jrn->pushed += 1;
}

int jrn_depth(const Journal *jrn) {
    return jrn->count;
}

bool jrn_can_rollback(const Journal *jrn, int steps) {
    return steps >= 1 && steps <= jrn->count;
}

int jrn_rollback(Journal *jrn, int steps, Snapshot *target) {
    Snapshot pending;
    int count = 0;
    pending.items = NULL;
    pending.count = 0;
    while (count < steps && jrn->count > 0) {
        JournalEntry *entry = &jrn->entries[jrn->count - 1];
        if (count > 0) {
            snapshot_free(&pending);
        }
        pending = entry->snap;
        entry->snap.items = NULL;
        entry->snap.count = 0;
        jrn->count -= 1;
        count += 1;
    }
    jrn->rollbacks += 1;
    *target = pending;
    return count;
}

const char *jrn_last_tag(const Journal *jrn) {
    if (jrn->count == 0) {
        return "-";
    }
    return jrn->entries[jrn->count - 1].tag;
}

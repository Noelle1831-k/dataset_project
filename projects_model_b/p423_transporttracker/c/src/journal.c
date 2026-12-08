#include "common.h"

void jrn_init(Journal *log) {
    memset(log, 0, sizeof(*log));
}

StatusCode jrn_record(Journal *log, const char *vid, const Vehicle *before) {
    JournalEntry *slot;
    if (log->len >= MAX_JOURNAL) {
        return ST_RANGE;
    }
    slot = &log->entries[log->len];
    memset(slot, 0, sizeof(*slot));
    dom_copy(slot->vid, ID_MAX, vid);
    if (before != NULL) {
        slot->had_before = 1;
        slot->before = *before;
    }
    log->len++;
    return ST_OK;
}

int64_t jrn_remaining(const Journal *log) {
    return (int64_t)log->len;
}

int64_t jrn_replay(Journal *log, Registry *reg, int64_t limit) {
    int64_t restored = 0;
    while (restored < limit) {
        JournalEntry *entry;
        if (log->len <= 0) {
            break;
        }
        log->len--;
        entry = &log->entries[log->len];
        if (entry->had_before) {
            reg_replace(reg, &entry->before);
        } else {
            reg_drop(reg, entry->vid);
        }
        restored++;
    }
    return restored;
}

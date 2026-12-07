#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

void jrn_record(Journal *journal, const Hunter *hunter, int kind, int64_t delta) {
    if (journal->count >= MAX_JOURNAL) {
        return;
    }
    JournalEntry *entry = &journal->items[journal->count];
    memset(entry, 0, sizeof(*entry));
    strncpy(entry->hunter_id, hunter->id, MAX_ID - 1);
    entry->kind = kind;
    entry->delta = delta;
    entry->snapshot = *hunter;
    journal->count += 1;
}

int jrn_count_for(const Journal *journal, const char *hunter_id) {
    int count = 0;
    for (int index = 0; index < journal->count; ++index) {
        if (strcmp(journal->items[index].hunter_id, hunter_id) == 0) {
            count += 1;
        }
    }
    return count;
}

StatusCode jrn_rollback(Journal *journal, Hunter *hunter, int steps,
                        int *actual, int *removed) {
    int matches[MAX_JOURNAL];
    int match_count = 0;
    for (int index = 0; index < journal->count; ++index) {
        if (strcmp(journal->items[index].hunter_id, hunter->id) == 0 &&
            match_count < MAX_JOURNAL) {
            matches[match_count] = index;
            match_count += 1;
        }
    }
    if (match_count == 0) {
        return ST_NO_HISTORY;
    }
    int used = steps < match_count ? steps : match_count;
    int target = matches[match_count - used];
    char hunter_id[MAX_ID];
    strncpy(hunter_id, hunter->id, MAX_ID - 1);
    hunter_id[MAX_ID - 1] = '\0';
    *hunter = journal->items[target].snapshot;
    int write_index = 0;
    int dropped = 0;
    for (int index = 0; index < journal->count; ++index) {
        if (index >= target &&
            strcmp(journal->items[index].hunter_id, hunter_id) == 0) {
            dropped += 1;
            continue;
        }
        if (write_index != index) {
            journal->items[write_index] = journal->items[index];
        }
        write_index += 1;
    }
    journal->count = write_index;
    *actual = used;
    *removed = dropped;
    return ST_OK;
}

int jrn_score_gains(const Journal *journal, const char *hunter_id,
                    int64_t *out, int cap) {
    int count = 0;
    for (int index = 0; index < journal->count && count < cap; ++index) {
        const JournalEntry *entry = &journal->items[index];
        if (entry->kind != JRN_HUNT) {
            continue;
        }
        if (hunter_id != NULL && hunter_id[0] != '\0' &&
            strcmp(entry->hunter_id, hunter_id) != 0) {
            continue;
        }
        out[count] = entry->delta;
        count += 1;
    }
    return count;
}

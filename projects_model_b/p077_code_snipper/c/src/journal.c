#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

StatusCode jrn_record(Journal *journal, int64_t id, bool existed, const Snippet *snippet) {
    if (journal->length >= JOURNAL_CAP) {
        return ST_CAPACITY;
    }
    Snapshot *entry = &journal->items[journal->length];
    entry->ident = id;
    entry->existed = existed;
    if (existed && snippet != NULL) {
        memcpy(&entry->snippet, snippet, sizeof(Snippet));
    } else {
        memset(&entry->snippet, 0, sizeof(Snippet));
    }
    journal->length += 1;
    return ST_OK;
}

int jrn_length(const Journal *journal) {
    return journal->length;
}

bool jrn_take(Journal *journal, int64_t steps, Snapshot *out, int *count) {
    if (steps < 0 || steps > journal->length) {
        return false;
    }
    const int amount = (int)steps;
    for (int index = 0; index < amount; ++index) {
        memcpy(&out[index], &journal->items[journal->length - 1 - index], sizeof(Snapshot));
    }
    journal->length -= amount;
    *count = amount;
    return true;
}

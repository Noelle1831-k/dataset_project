#include "common.h"

void jrn_init(JournalLog *journal) {
    journal->count = 0;
}

void jrn_capture(JournalLog *journal, const Subscriber *user) {
    if (journal->count >= MAX_JOURNAL) {
        return;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    strncpy(entry->uid, user->uid, CODE_LEN - 1);
    entry->version = user->version;
    entry->day = user->day;
    entry->window = user->window;
    entry->sel_count = user->sel_count;
    for (int index = 0; index < user->sel_count; index++) {
        entry->item_index[index] = user->item_index[index];
        entry->quantity[index] = user->quantity[index];
    }
    journal->count++;
}

StatusCode jrn_restore(JournalLog *journal, Subscriber *user) {
    int found = -1;
    for (int index = journal->count - 1; index >= 0; index--) {
        if (strcmp(journal->entries[index].uid, user->uid) == 0) {
            found = index;
            break;
        }
    }
    if (found < 0) {
        return ST_EMPTY;
    }
    const JournalEntry *entry = &journal->entries[found];
    user->version = entry->version;
    user->day = entry->day;
    user->window = entry->window;
    user->sel_count = entry->sel_count;
    for (int index = 0; index < entry->sel_count; index++) {
        user->item_index[index] = entry->item_index[index];
        user->quantity[index] = entry->quantity[index];
    }
    for (int index = found; index + 1 < journal->count; index++) {
        journal->entries[index] = journal->entries[index + 1];
    }
    journal->count--;
    return ST_OK;
}

int jrn_depth(const JournalLog *journal, const char *uid) {
    int depth = 0;
    for (int index = 0; index < journal->count; index++) {
        if (strcmp(journal->entries[index].uid, uid) == 0) {
            depth++;
        }
    }
    return depth;
}

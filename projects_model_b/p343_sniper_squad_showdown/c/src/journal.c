#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_record(Journal *journal, const char *command, const char *arg) {
    Entry entry;
    int slot = 0;

    journal->seq += 1;
    memset(&entry, 0, sizeof(entry));
    entry.seq = journal->seq;
    snprintf(entry.command, sizeof(entry.command), "%s", command);
    snprintf(entry.arg, sizeof(entry.arg), "%s", arg);

    if (journal->count < MAX_JOURNAL) {
        slot = (journal->head + journal->count) % MAX_JOURNAL;
        journal->entries[slot] = entry;
        journal->count += 1;
    } else {
        slot = journal->head;
        journal->entries[slot] = entry;
        journal->head = (journal->head + 1) % MAX_JOURNAL;
    }
}

int jrn_tail(const Journal *journal, int64_t steps, Entry *out, int cap) {
    int wanted = 0;
    int start = 0;
    int index = 0;

    if (steps > (int64_t)MAX_JOURNAL) {
        steps = (int64_t)MAX_JOURNAL;
    }
    if (steps <= 0 || journal->count == 0) {
        return 0;
    }
    wanted = (int)steps;
    if (wanted > journal->count) {
        wanted = journal->count;
    }
    if (wanted > cap) {
        wanted = cap;
    }
    start = (journal->head + journal->count - wanted + MAX_JOURNAL) %
            MAX_JOURNAL;
    for (; index < wanted; ++index) {
        out[index] = journal->entries[(start + index) % MAX_JOURNAL];
    }
    return wanted;
}

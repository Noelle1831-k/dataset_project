#include "common.h"

void jrn_record(JournalLog *journal, const Player *before, const Player *after) {
    if (journal->count >= JRN_CAP) {
        memmove(&journal->entries[0], &journal->entries[1],
                (size_t)(JRN_CAP - 1) * sizeof(JournalEntry));
        journal->count = JRN_CAP - 1;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    snprintf(entry->name, sizeof(entry->name), "%s", after->name);
    dom_snapshot(before, &entry->before);
    dom_snapshot(after, &entry->after);
    journal->count += 1;
}

int jrn_depth(const JournalLog *journal, const char *name) {
    int depth = 0;
    for (int i = 0; i < journal->count; ++i) {
        if (strcmp(journal->entries[i].name, name) == 0) {
            depth += 1;
        }
    }
    return depth;
}

void jrn_clear(JournalLog *journal, const char *name) {
    int write = 0;
    for (int i = 0; i < journal->count; ++i) {
        if (strcmp(journal->entries[i].name, name) != 0) {
            if (write != i) {
                journal->entries[write] = journal->entries[i];
            }
            write += 1;
        }
    }
    journal->count = write;
}

int jrn_rollback(JournalLog *journal, Player *player, int steps) {
    int matches = jrn_depth(journal, player->name);
    int actual = steps < matches ? steps : matches;
    int start = -1;
    if (actual == 0) {
        return 0;
    }
    int needed = actual;
    for (int i = journal->count - 1; i >= 0; --i) {
        if (strcmp(journal->entries[i].name, player->name) == 0) {
            needed -= 1;
            if (needed == 0) {
                start = i;
                break;
            }
        }
    }
    if (start < 0) {
        return 0;
    }
    dom_restore(player, &journal->entries[start].before);
    int write = 0;
    for (int i = 0; i < journal->count; ++i) {
        if (i >= start && strcmp(journal->entries[i].name, player->name) == 0) {
            continue;
        }
        if (write != i) {
            journal->entries[write] = journal->entries[i];
        }
        write += 1;
    }
    journal->count = write;
    journal->replay_total += actual;
    return actual;
}

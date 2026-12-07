#include "common.h"

void jrn_init(JournalLog *journal) {
    journal->count = 0;
}

void jrn_record(JournalLog *journal, const Image *image) {
    if (journal->count >= JRN_MAX) return;
    JournalEntry *entry = &journal->entries[journal->count];
    snprintf(entry->id, sizeof(entry->id), "%s", image->id);
    dom_clone_image(&entry->snapshot, image);
    journal->count += 1;
}

int jrn_depth(const JournalLog *journal, const char *id) {
    int depth = 0;
    for (int index = 0; index < journal->count; index++) {
        if (strcmp(journal->entries[index].id, id) == 0) depth++;
    }
    return depth;
}

StatusCode jrn_rewind(JournalLog *journal, Registry *registry, const char *id,
                      int64_t steps) {
    int depth = jrn_depth(journal, id);
    if (depth == 0) return ST_EMPTY;
    if (steps > depth) return ST_LIMIT;
    int remaining = (int)steps;
    int start = -1;
    for (int index = journal->count - 1; index >= 0; index--) {
        if (strcmp(journal->entries[index].id, id) != 0) continue;
        remaining--;
        if (remaining == 0) {
            start = index;
            break;
        }
    }
    if (start < 0) return ST_EMPTY;
    Image snapshot = journal->entries[start].snapshot;
    int write = 0;
    for (int index = 0; index < journal->count; index++) {
        if (index >= start && strcmp(journal->entries[index].id, id) == 0) {
            continue;
        }
        journal->entries[write++] = journal->entries[index];
    }
    journal->count = write;
    reg_replace(registry, &snapshot);
    return ST_OK;
}

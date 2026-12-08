#include "common.h"

bool jrn_init(Journal *journal) {
    journal->entries = (SavedState *)calloc(MAX_JOURNAL, sizeof(SavedState));
    journal->count = 0;
    return journal->entries != NULL;
}

void jrn_free(Journal *journal) {
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
}

bool jrn_record(Journal *journal, const SavedState *state) {
    if (journal->count >= MAX_JOURNAL) return false;
    journal->entries[journal->count] = *state;
    journal->count++;
    return true;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

int64_t jrn_rewind(Journal *journal, int64_t steps, SavedState *restored) {
    int actual = (int)steps < journal->count ? (int)steps : journal->count;
    if (actual <= 0) return 0;
    *restored = journal->entries[journal->count - actual];
    journal->count -= actual;
    return actual;
}

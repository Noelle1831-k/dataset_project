#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

bool jrn_push_owned(Journal *journal, Registry *snapshot) {
    if (snapshot == NULL) {
        return false;
    }
    if (journal->count >= MAX_JOURNAL) {
        free(journal->items[0]);
        memmove(&journal->items[0], &journal->items[1],
                (MAX_JOURNAL - 1) * sizeof(Registry *));
        journal->count = MAX_JOURNAL - 1;
    }
    journal->items[journal->count] = snapshot;
    journal->count += 1;
    return true;
}

JrnResult jrn_rollback(Journal *journal, size_t count) {
    JrnResult result;
    result.actual = 0;
    result.snapshot = NULL;
    while (result.actual < count && journal->count > 0) {
        Registry *snap;
        journal->count -= 1;
        snap = journal->items[journal->count];
        journal->items[journal->count] = NULL;
        if (result.snapshot != NULL) {
            free(result.snapshot);
        }
        result.snapshot = snap;
        result.actual += 1;
    }
    return result;
}

size_t jrn_depth(const Journal *journal) {
    return journal->count;
}

void jrn_free(Journal *journal) {
    for (size_t index = 0; index < journal->count; index += 1) {
        free(journal->items[index]);
        journal->items[index] = NULL;
    }
    journal->count = 0;
}

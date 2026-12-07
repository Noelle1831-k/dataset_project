#include "common.h"

int jrn_init(Journal *journal, const Registry *initial) {
    journal->versions = NULL;
    journal->count = 0;
    journal->capacity = 0;
    return jrn_record(journal, initial);
}

int jrn_record(Journal *journal, const Registry *state) {
    if (journal->count >= journal->capacity) {
        int capacity = journal->capacity == 0 ? 8 : journal->capacity * 2;
        Registry *versions = realloc(journal->versions,
                                     (size_t)capacity * sizeof(Registry));
        if (versions == NULL) {
            return -1;
        }
        journal->versions = versions;
        journal->capacity = capacity;
    }
    Registry *slot = &journal->versions[journal->count];
    if (!reg_copy(slot, state)) {
        return -1;
    }
    journal->count++;
    return journal->count - 1;
}

int jrn_current(const Journal *journal) {
    return journal->count - 1;
}

bool jrn_contains(const Journal *journal, int64_t version) {
    return version >= 0 && version < (int64_t)journal->count;
}

const Registry *jrn_get(const Journal *journal, int version) {
    if (version < 0 || version >= journal->count) {
        return NULL;
    }
    return &journal->versions[version];
}

void jrn_free(Journal *journal) {
    for (int index = 0; index < journal->count; index++) {
        reg_free(&journal->versions[index]);
    }
    free(journal->versions);
    journal->versions = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

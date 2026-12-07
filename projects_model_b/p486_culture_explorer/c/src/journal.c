#include "common.h"

void jrn_init(Journal *journal) {
    journal->shots = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    for (int index = 0; index < journal->depth; index += 1) {
        free(journal->shots[index].image);
    }
    free(journal->shots);
    journal->shots = NULL;
    journal->depth = 0;
    journal->capacity = 0;
}

bool jrn_record(Journal *journal, Registry *registry) {
    if (journal->depth == journal->capacity) {
        int next = journal->capacity == 0 ? 8 : journal->capacity * 2;
        Snapshot *grown = realloc(journal->shots, (size_t)next * sizeof(Snapshot));
        if (grown == NULL) {
            return false;
        }
        journal->shots = grown;
        journal->capacity = next;
    }
    DomItem *image = NULL;
    int count = reg_copy_image(registry, &image);
    if (count < 0) {
        return false;
    }
    journal->shots[journal->depth].image = image;
    journal->shots[journal->depth].count = count;
    journal->depth += 1;
    return true;
}

bool jrn_undo(Journal *journal, Registry *registry, int64_t count) {
    if (count < 1 || count > (int64_t)journal->depth) {
        return false;
    }
    for (int64_t step = 0; step < count; step += 1) {
        journal->depth -= 1;
        Snapshot snapshot = journal->shots[journal->depth];
        reg_load(registry, snapshot.image, snapshot.count);
    }
    return true;
}

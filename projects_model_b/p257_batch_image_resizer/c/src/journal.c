#include "common.h"

void jrn_init(Journal *journal, size_t limit) {
    journal->len = 0;
    journal->cap = 8;
    journal->limit = limit;
    journal->frames = (Snapshot *)calloc(journal->cap, sizeof(Snapshot));
}

static int jrn_grow(Journal *journal) {
    if (journal->len < journal->cap) {
        return 1;
    }
    size_t next = journal->cap * 2;
    Snapshot *grown = (Snapshot *)realloc(journal->frames, next * sizeof(Snapshot));
    if (grown == NULL) {
        return 0;
    }
    journal->frames = grown;
    journal->cap = next;
    return 1;
}

void jrn_record(Journal *journal, const Registry *registry, const char *label) {
    (void)label;
    if (journal->limit == 0) {
        return;
    }
    if (journal->len >= journal->limit) {
        free(journal->frames[0].items);
        for (size_t i = 1; i < journal->len; i++) {
            journal->frames[i - 1] = journal->frames[i];
        }
        journal->len--;
    }
    if (!jrn_grow(journal)) {
        return;
    }
    ImageRecord *copy = NULL;
    size_t count = 0;
    if (!reg_snapshot(registry, &copy, &count)) {
        return;
    }
    journal->frames[journal->len].items = copy;
    journal->frames[journal->len].count = count;
    journal->len++;
}

int jrn_rewind(Journal *journal, Registry *registry, size_t steps) {
    if (steps > journal->len) {
        return 0;
    }
    size_t base = journal->len - steps;
    if (steps > 0) {
        reg_restore(registry, journal->frames[base].items, journal->frames[base].count);
    }
    for (size_t i = base; i < journal->len; i++) {
        free(journal->frames[i].items);
        journal->frames[i].items = NULL;
        journal->frames[i].count = 0;
    }
    journal->len = base;
    return 1;
}

size_t jrn_size(const Journal *journal) {
    return journal->len;
}

void jrn_free(Journal *journal) {
    for (size_t i = 0; i < journal->len; i++) {
        free(journal->frames[i].items);
    }
    free(journal->frames);
    journal->frames = NULL;
    journal->len = 0;
    journal->cap = 0;
}

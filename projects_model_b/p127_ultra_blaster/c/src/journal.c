#include "common.h"

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_clear(Journal *journal) {
    int index;
    for (index = 0; index < journal->count; index += 1) {
        free(journal->items[index].enemies);
        journal->items[index].enemies = NULL;
    }
    journal->count = 0;
}

int jrn_record(Journal *journal, const World *world, const Registry *reg) {
    Snapshot *snapshot;
    int index;
    if (journal->count == journal->capacity) {
        int next = journal->capacity == 0 ? 16 : journal->capacity * 2;
        Snapshot *grown = (Snapshot *)realloc(journal->items,
                                              (size_t)next * sizeof(Snapshot));
        if (grown == NULL) {
            return 0;
        }
        journal->items = grown;
        journal->capacity = next;
    }
    snapshot = &journal->items[journal->count];
    snapshot->world = *world;
    snapshot->count = reg->count;
    snapshot->enemies = NULL;
    if (reg->count > 0) {
        snapshot->enemies = (DomEnemy *)malloc((size_t)reg->count * sizeof(DomEnemy));
        if (snapshot->enemies == NULL) {
            return 0;
        }
        for (index = 0; index < reg->count; index += 1) {
            snapshot->enemies[index] = reg->items[index];
        }
    }
    journal->count += 1;
    return 1;
}

bool jrn_rollback(Journal *journal, int64_t count, World *world,
                  DomEnemy **enemies, int *out_count) {
    int keep;
    int index;
    Snapshot *chosen;
    if (count < 1 || count > (int64_t)journal->count) {
        return false;
    }
    keep = journal->count - (int)count;
    chosen = &journal->items[keep];
    *world = chosen->world;
    *out_count = chosen->count;
    *enemies = NULL;
    if (chosen->count > 0) {
        *enemies = (DomEnemy *)malloc((size_t)chosen->count * sizeof(DomEnemy));
        if (*enemies == NULL) {
            return false;
        }
        for (index = 0; index < chosen->count; index += 1) {
            (*enemies)[index] = chosen->enemies[index];
        }
    }
    for (index = keep; index < journal->count; index += 1) {
        free(journal->items[index].enemies);
        journal->items[index].enemies = NULL;
    }
    journal->count = keep;
    return true;
}

void jrn_free(Journal *journal) {
    jrn_clear(journal);
    free(journal->items);
    journal->items = NULL;
    journal->capacity = 0;
}

#include "app.h"

void record(History *hist, int kind, int id, const Task *snapshot) {
    if (hist->depth == HISTORY_LIMIT) {
        for (int index = 0; index + 1 < HISTORY_LIMIT; index++) {
            hist->stack[index] = hist->stack[index + 1];
        }
        hist->depth -= 1;
    }
    Record *entry = &hist->stack[hist->depth];
    entry->kind = kind;
    entry->id = id;
    entry->snapshot.valid = 0;
    if (snapshot != NULL) {
        entry->snapshot.valid = 1;
        entry->snapshot.task = *snapshot;
    }
    hist->depth += 1;
}

void undo(Store *db, History *hist) {
    if (hist->depth == 0) {
        printf("ERR EMPTY\n");
        return;
    }
    hist->depth -= 1;
    Record entry = hist->stack[hist->depth];
    int id = entry.id;
    if (entry.kind == KIND_ADD) {
        Task removed;
        if (!remove_task(db, id, &removed)) {
            printf("ERR STATE\n");
            return;
        }
        printf("OK UNDO ADD %d\n", id);
        return;
    }
    if (entry.kind == KIND_UPDATE) {
        if (!replace_task(db, &entry.snapshot.task)) {
            printf("ERR STATE\n");
            return;
        }
        printf("OK UNDO UPDATE %d\n", id);
        return;
    }
    if (entry.kind == KIND_DEL) {
        if (!insert_task(db, &entry.snapshot.task)) {
            printf("ERR STATE\n");
            return;
        }
        printf("OK UNDO DEL %d\n", id);
        return;
    }
    if (entry.kind == KIND_DONE) {
        if (!replace_task(db, &entry.snapshot.task)) {
            printf("ERR STATE\n");
            return;
        }
        printf("OK UNDO DONE %d\n", id);
        return;
    }
    printf("ERR STATE\n");
}

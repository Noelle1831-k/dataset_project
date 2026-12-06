#include "app.h"

void history_record(History *hist, const char *kind, int id, int prev_emp, int prev_pct) {
    int i = 0;
    Delta *slot = NULL;
    if (hist->count >= MAX_HISTORY) {
        for (i = 1; i < hist->count; i += 1) {
            hist->items[i - 1] = hist->items[i];
        }
        hist->count -= 1;
    }
    slot = &hist->items[hist->count];
    copy_text(slot->kind, sizeof(slot->kind), kind);
    slot->id = id;
    slot->prev_emp = prev_emp;
    slot->prev_pct = prev_pct;
    hist->count += 1;
}

void undo_last(Store *st, History *hist) {
    Delta delta;
    Task *task = NULL;
    if (hist->count == 0) {
        printf("ERR UNDO_EMPTY\n");
        return;
    }
    hist->count -= 1;
    delta = hist->items[hist->count];
    if (strcmp(delta.kind, "EMP") == 0) {
        delete_emp(st, delta.id);
    } else if (strcmp(delta.kind, "TASK") == 0) {
        delete_task(st, delta.id);
    } else if (strcmp(delta.kind, "ASSIGN") == 0 || strcmp(delta.kind, "MOVE") == 0) {
        task = find_task(st, delta.id);
        if (task != NULL) {
            task->emp = delta.prev_emp;
        }
    } else if (strcmp(delta.kind, "PROG") == 0) {
        task = find_task(st, delta.id);
        if (task != NULL) {
            task->pct = delta.prev_pct;
        }
    }
    printf("OK UNDO %s\n", delta.kind);
}

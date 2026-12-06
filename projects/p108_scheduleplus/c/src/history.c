#include "app.h"

void history_push(HistoryStack *hist, const char *op, const Task *task) {
    if (hist->count >= MAX_HISTORY) {
        int i = 1;
        while (i < hist->count) {
            hist->records[i - 1] = hist->records[i];
            i += 1;
        }
        hist->count -= 1;
    }
    HistoryRecord *rec = &hist->records[hist->count];
    strncpy(rec->op, op, 7);
    rec->op[7] = '\0';
    rec->task = *task;
    hist->count += 1;
}

int history_pop(HistoryStack *hist, HistoryRecord *out) {
    if (hist->count <= 0) {
        return 0;
    }
    hist->count -= 1;
    *out = hist->records[hist->count];
    return 1;
}

#include "app.h"

void history_record(State *st, const char *label) {
    HistoryEntry *entry = NULL;
    int i = 0;
    int j = 0;
    if (st->hist_count >= MAX_HISTORY) {
        for (i = 1; i < MAX_HISTORY; i++) {
            st->history[i - 1] = st->history[i];
        }
        st->hist_count = MAX_HISTORY - 1;
    }
    entry = &st->history[st->hist_count];
    for (i = 0; label[i] != '\0' && i < WORD_LEN; i++) {
        entry->label[i] = label[i];
    }
    entry->label[i] = '\0';
    entry->snap.budget = st->budget;
    entry->snap.step = st->step;
    entry->snap.emp_count = st->emp_count;
    for (j = 0; j < st->emp_count; j++) {
        employee_copy(&entry->snap.employees[j], &st->employees[j]);
    }
    st->hist_count++;
}

int history_undo(State *st, char *label_out) {
    HistoryEntry *entry = NULL;
    Snapshot *snap = NULL;
    int i = 0;
    if (st->hist_count <= 0) {
        return 0;
    }
    entry = &st->history[st->hist_count - 1];
    st->hist_count--;
    snap = &entry->snap;
    for (i = 0; entry->label[i] != '\0' && i < WORD_LEN; i++) {
        label_out[i] = entry->label[i];
    }
    label_out[i] = '\0';
    st->budget = snap->budget;
    st->step = snap->step;
    st->emp_count = snap->emp_count;
    for (i = 0; i < snap->emp_count; i++) {
        employee_copy(&st->employees[i], &snap->employees[i]);
    }
    return 1;
}

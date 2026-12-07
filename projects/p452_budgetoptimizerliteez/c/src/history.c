#include "app.h"

int push_history(Store *st, const HistRecord *record) {
    if (st->n_hist >= MAX_HISTORY) {
        return 0;
    }
    st->hist[st->n_hist] = *record;
    st->n_hist += 1;
    return 1;
}

void handle_undo(Store *st) {
    HistRecord record;
    if (st->n_hist == 0) {
        printf("ERR NOTHING\n");
        return;
    }
    st->n_hist -= 1;
    record = st->hist[st->n_hist];
    if (record.tag == 0) {
        Item discarded;
        store_remove(st, record.id, &discarded);
    } else if (record.tag == 1) {
        Item *entry = store_find(st, record.id);
        if (entry != NULL) {
            entry->cents = record.old_cents;
            entry->day = record.old_day;
        }
    } else if (record.tag == 2) {
        store_add(st, &record.snapshot);
    } else {
        if (record.had_goal == 0) {
            remove_goal(st, record.cat);
        } else {
            set_goal(st, record.cat, record.old_limit);
        }
    }
    printf("OK UNDO %d\n", st->n_hist);
}

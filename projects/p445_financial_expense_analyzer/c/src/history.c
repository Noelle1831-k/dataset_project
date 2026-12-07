#include "app.h"

/* Undo stack storing the inverse description of every accepted mutation. */

void hist_init(Hist *hist) {
    hist->top = 0;
}

static Action *push_action(Hist *hist) {
    if (hist->top >= MAX_ACTIONS) {
        hist->top = MAX_ACTIONS - 1;
    }
    Action *slot = &hist->entries[hist->top];
    hist->top += 1;
    slot->eid = 0;
    slot->old_amount = 0;
    slot->cat[0] = '\0';
    slot->had = false;
    slot->prev = 0;
    return slot;
}

void hist_record_add(Hist *hist, int eid) {
    Action *slot = push_action(hist);
    slot->kind = ACT_ADD;
    slot->eid = eid;
}

void hist_record_update(Hist *hist, int eid, long long old_amount) {
    Action *slot = push_action(hist);
    slot->kind = ACT_UPDATE;
    slot->eid = eid;
    slot->old_amount = old_amount;
}

void hist_record_delete(Hist *hist, const Expense *exp) {
    Action *slot = push_action(hist);
    slot->kind = ACT_DELETE;
    slot->eid = exp->eid;
    slot->rec = *exp;
}

void hist_record_budget(Hist *hist, const char *cat, bool had, long long prev) {
    Action *slot = push_action(hist);
    slot->kind = ACT_BUDGET;
    strcpy(slot->cat, cat);
    slot->had = had;
    slot->prev = prev;
}

void cmd_undo(Store *store, Hist *hist, char tokens[][TOKEN_LEN], int count) {
    (void)tokens;
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (hist->top <= 0) {
        printf("ERR UNDO\n");
        return;
    }
    hist->top -= 1;
    Action action = hist->entries[hist->top];
    if (action.kind == ACT_ADD) {
        Expense dropped;
        store_drop(store, action.eid, &dropped);
        printf("OK UNDO ADD\n");
    } else if (action.kind == ACT_UPDATE) {
        Expense *exp = store_get(store, action.eid);
        if (exp != NULL) {
            exp->amount = action.old_amount;
        }
        printf("OK UNDO UPD\n");
    } else if (action.kind == ACT_DELETE) {
        store_put(store, &action.rec);
        printf("OK UNDO DEL\n");
    } else {
        if (action.had) {
            bool was = false;
            long long prev = 0;
            budget_set(store, action.cat, action.prev, &was, &prev);
        } else {
            budget_drop(store, action.cat);
        }
        printf("OK UNDO BUDGET\n");
    }
}

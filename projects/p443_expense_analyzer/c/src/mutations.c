#include "app.h"

static char msg[OUT_MAX];

const char *mut_add(Store *st, History *h, int id, const char *cat,
                    long long amount, int day) {
    if (store_get(st, id) != NULL) {
        return "ERR DUP_ID";
    }
    Item item;
    memset(&item, 0, sizeof(Item));
    item.id = id;
    strncpy(item.category, cat, CAT_MAX - 1);
    item.amount = amount;
    item.day = day;
    if (!store_put(st, &item)) {
        return "ERR INTERNAL";
    }
    Action act;
    memset(&act, 0, sizeof(Action));
    strcpy(act.kind, "del");
    act.id = id;
    history_push(h, &act);
    snprintf(msg, OUT_MAX, "OK ADD %d", id);
    return msg;
}

const char *mut_update(Store *st, History *h, int id, long long amount, int day) {
    Item *old = store_get(st, id);
    if (old == NULL) {
        return "ERR NO_ID";
    }
    long long prev_amount = old->amount;
    int prev_day = old->day;
    old->amount = amount;
    old->day = day;
    Action act;
    memset(&act, 0, sizeof(Action));
    strcpy(act.kind, "restore");
    act.id = id;
    act.amount = prev_amount;
    act.day = prev_day;
    history_push(h, &act);
    snprintf(msg, OUT_MAX, "OK UPDATE %d", id);
    return msg;
}

const char *mut_del(Store *st, History *h, int id) {
    Item *old = store_drop(st, id);
    if (old == NULL) {
        return "ERR NO_ID";
    }
    Action act;
    memset(&act, 0, sizeof(Action));
    strcpy(act.kind, "recreate");
    act.id = old->id;
    strncpy(act.category, old->category, CAT_MAX - 1);
    act.amount = old->amount;
    act.day = old->day;
    free(old);
    history_push(h, &act);
    snprintf(msg, OUT_MAX, "OK DEL %d", id);
    return msg;
}

const char *mut_budget(Store *st, History *h, const char *cat, long long cents) {
    long long prev = store_set_budget(st, cat, cents);
    Action act;
    memset(&act, 0, sizeof(Action));
    strcpy(act.kind, "rebudget");
    strncpy(act.category, cat, CAT_MAX - 1);
    act.cents = prev;
    history_push(h, &act);
    snprintf(msg, OUT_MAX, "OK BUDGET %s %lld", cat, cents);
    return msg;
}

bool mut_restore(Store *st, const Action *act) {
    if (strcmp(act->kind, "del") == 0) {
        Item *gone = store_drop(st, act->id);
        if (gone != NULL) {
            free(gone);
        }
        return true;
    }
    if (strcmp(act->kind, "recreate") == 0) {
        Item item;
        memset(&item, 0, sizeof(Item));
        item.id = act->id;
        strncpy(item.category, act->category, CAT_MAX - 1);
        item.amount = act->amount;
        item.day = act->day;
        return store_put(st, &item);
    }
    if (strcmp(act->kind, "restore") == 0) {
        Item *current = store_get(st, act->id);
        if (current != NULL) {
            current->amount = act->amount;
            current->day = act->day;
        }
        return true;
    }
    if (strcmp(act->kind, "rebudget") == 0) {
        store_set_budget(st, act->category, act->cents);
        return true;
    }
    return false;
}

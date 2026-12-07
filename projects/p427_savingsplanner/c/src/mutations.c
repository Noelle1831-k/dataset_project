#include "app.h"

void cmd_open(Store *store, History *hist, const char *id, const char *name,
              long long target) {
    if (store_find(store, id) != NULL) {
        printf("ERR DUPID\n");
        return;
    }
    if (store_is_full(store)) {
        printf("ERR LIMIT\n");
        return;
    }
    if (target < 0 || target > MONEY_LIMIT) {
        printf("ERR RANGE\n");
        return;
    }
    history_push(hist, "OPEN", id, 0, NULL);
    if (store_add(store, id, name, target) < 0) {
        printf("ERR LIMIT\n");
        return;
    }
    store->op_count += 1;
    printf("OK OPEN %s\n", id);
}

void cmd_deposit(Store *store, History *hist, const char *id, long long amount) {
    Account *acc = store_find(store, id);
    if (acc == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    if (amount <= 0) {
        printf("ERR RANGE\n");
        return;
    }
    if (acc->balance + amount > INT_LIMIT) {
        printf("ERR RANGE\n");
        return;
    }
    history_push(hist, "DEPOSIT", id, 1, acc);
    acc->balance += amount;
    store->op_count += 1;
    printf("OK DEPOSIT %s %lld\n", id, acc->balance);
}

void cmd_withdraw(Store *store, History *hist, const char *id, long long amount) {
    Account *acc = store_find(store, id);
    if (acc == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    if (amount <= 0) {
        printf("ERR RANGE\n");
        return;
    }
    if (amount > acc->balance) {
        printf("ERR INSUFFICIENT\n");
        return;
    }
    history_push(hist, "WITHDRAW", id, 1, acc);
    acc->balance -= amount;
    store->op_count += 1;
    printf("OK WITHDRAW %s %lld\n", id, acc->balance);
}

void cmd_setgoal(Store *store, History *hist, const char *id, long long target) {
    Account *acc = store_find(store, id);
    if (acc == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    if (target < 0 || target > MONEY_LIMIT) {
        printf("ERR RANGE\n");
        return;
    }
    history_push(hist, "SETGOAL", id, 1, acc);
    acc->target = target;
    store->op_count += 1;
    printf("OK SETGOAL %s %lld\n", id, target);
}

void cmd_undo(Store *store, History *hist) {
    UndoRecord record;
    Account *acc = NULL;
    if (!history_pop(hist, &record)) {
        printf("ERR UNDO_EMPTY\n");
        return;
    }
    if (!record.existed) {
        store_remove(store, record.id);
    } else {
        acc = store_find(store, record.id);
        if (acc == NULL) {
            store_add(store, record.prior.id, record.prior.name, record.prior.target);
            acc = store_find(store, record.id);
            if (acc != NULL) {
                acc->balance = record.prior.balance;
            }
        } else {
            acc->balance = record.prior.balance;
            acc->target = record.prior.target;
            snprintf(acc->name, sizeof(acc->name), "%s", record.prior.name);
        }
    }
    printf("OK UNDO %s %s\n", record.kind, record.id);
}

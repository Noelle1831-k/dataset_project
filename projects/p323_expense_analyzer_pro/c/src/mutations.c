#include "app.h"

#include <stddef.h>

static char message[128];

const char *cmd_add(Store *store, int argc, char *argv[]) {
    long long amount = 0;
    long long date = 0;
    Record record;
    if (argc != 4) {
        return "ERR ARG_COUNT";
    }
    if (!valid_id(argv[0])) {
        return "ERR ID";
    }
    if (!valid_category(argv[1])) {
        return "ERR CAT";
    }
    if (!parse_amount(argv[2], &amount)) {
        return "ERR AMOUNT";
    }
    if (!parse_date(argv[3], &date)) {
        return "ERR DATE";
    }
    if (store_has(store, argv[0])) {
        return "ERR DUP";
    }
    store_put(store, argv[0], argv[1], amount, date);
    memset(&record, 0, sizeof(record));
    snprintf(record.kind, sizeof(record.kind), "%s", "ADD");
    snprintf(record.id, sizeof(record.id), "%s", argv[0]);
    history_push(store, &record);
    snprintf(message, sizeof(message), "OK ADD %s", argv[0]);
    return message;
}

const char *cmd_update(Store *store, int argc, char *argv[]) {
    long long amount = 0;
    long long date = 0;
    Item snapshot;
    Record record;
    const Item *previous = NULL;
    if (argc != 4) {
        return "ERR ARG_COUNT";
    }
    if (!valid_id(argv[0])) {
        return "ERR ID";
    }
    if (!valid_category(argv[1])) {
        return "ERR CAT";
    }
    if (!parse_amount(argv[2], &amount)) {
        return "ERR AMOUNT";
    }
    if (!parse_date(argv[3], &date)) {
        return "ERR DATE";
    }
    if (!store_has(store, argv[0])) {
        return "ERR NOT_FOUND";
    }
    previous = store_get(store, argv[0]);
    snapshot = *previous;
    store_put(store, argv[0], argv[1], amount, date);
    memset(&record, 0, sizeof(record));
    snprintf(record.kind, sizeof(record.kind), "%s", "UPDATE");
    snprintf(record.id, sizeof(record.id), "%s", argv[0]);
    snprintf(record.cat, sizeof(record.cat), "%s", snapshot.cat);
    record.amount = snapshot.amount;
    record.date = snapshot.date;
    history_push(store, &record);
    snprintf(message, sizeof(message), "OK UPDATE %s", argv[0]);
    return message;
}

const char *cmd_del(Store *store, int argc, char *argv[]) {
    Item snapshot;
    Record record;
    const Item *previous = NULL;
    if (argc != 1) {
        return "ERR ARG_COUNT";
    }
    if (!valid_id(argv[0])) {
        return "ERR ID";
    }
    if (!store_has(store, argv[0])) {
        return "ERR NOT_FOUND";
    }
    previous = store_get(store, argv[0]);
    snapshot = *previous;
    store_remove(store, argv[0]);
    memset(&record, 0, sizeof(record));
    snprintf(record.kind, sizeof(record.kind), "%s", "DEL");
    snprintf(record.id, sizeof(record.id), "%s", argv[0]);
    snprintf(record.cat, sizeof(record.cat), "%s", snapshot.cat);
    record.amount = snapshot.amount;
    record.date = snapshot.date;
    history_push(store, &record);
    snprintf(message, sizeof(message), "OK DEL %s", argv[0]);
    return message;
}

const char *cmd_budget(Store *store, int argc, char *argv[]) {
    long long limit = 0;
    Record record;
    if (argc != 2) {
        return "ERR ARG_COUNT";
    }
    if (!valid_category(argv[0])) {
        return "ERR CAT";
    }
    if (!parse_amount(argv[1], &limit)) {
        return "ERR AMOUNT";
    }
    memset(&record, 0, sizeof(record));
    snprintf(record.kind, sizeof(record.kind), "%s", "BUDGET");
    snprintf(record.cat, sizeof(record.cat), "%s", argv[0]);
    record.had = store_has_budget(store, argv[0]) ? 1 : 0;
    record.prev = store_budget_of(store, argv[0]);
    store_set_budget(store, argv[0], limit);
    history_push(store, &record);
    snprintf(message, sizeof(message), "OK BUDGET %s %lld", argv[0], limit);
    return message;
}

const char *cmd_undo(Store *store, int argc, char *argv[]) {
    Record record;
    (void)argv;
    if (argc != 0) {
        return "ERR ARG_COUNT";
    }
    if (!history_pop(store, &record)) {
        return "ERR UNDO_EMPTY";
    }
    apply_inverse(store, &record);
    snprintf(message, sizeof(message), "OK UNDO %s", record.kind);
    return message;
}

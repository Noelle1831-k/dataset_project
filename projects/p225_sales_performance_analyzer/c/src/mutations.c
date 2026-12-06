#include "app.h"

void cmd_add(Store *store, History *history, int argc, char *argv[]) {
    need_argc(argc, 6);
    int rid = parse_id(argv[1]);
    const char *rep = parse_name(argv[2]);
    const char *region = parse_region(argv[3]);
    int amount = parse_amount(argv[4]);
    int units = parse_units(argv[5]);
    if (store_has(store, rid)) {
        fail("DUP");
    }
    Record rec = make_record(rid, rep, region, amount, units);
    store_insert(store, rec);
    Action action = make_action("ADD", rid, amount, units);
    action.rec = rec;
    history_push(history, action);
    printf("OK ADD %d\n", rid);
}

void cmd_update(Store *store, History *history, int argc, char *argv[]) {
    need_argc(argc, 4);
    int rid = parse_id(argv[1]);
    int amount = parse_amount(argv[2]);
    int units = parse_units(argv[3]);
    Record rec = *store_require(store, rid);
    Action action = make_action("UPDATE", rid, rec.amount, rec.units);
    if (amount != rec.amount || units != rec.units) {
        store_replace(store, rid, amount, units);
    }
    history_push(history, action);
    printf("OK UPDATE %d\n", rid);
}

void cmd_delete(Store *store, History *history, int argc, char *argv[]) {
    need_argc(argc, 2);
    int rid = parse_id(argv[1]);
    Record rec = *store_require(store, rid);
    store_remove(store, rid, NULL);
    Action action = make_action("DEL", rid, rec.amount, rec.units);
    action.rec = rec;
    history_push(history, action);
    printf("OK DEL %d\n", rid);
}

void cmd_undo(Store *store, History *history, int argc) {
    need_argc(argc, 1);
    Action action;
    if (!history_pop(history, &action)) {
        fail("EMPTY");
    }
    const char *op = apply_inverse(store, &action);
    if (strcmp(op, "NONE") == 0) {
        fail("EMPTY");
    }
    printf("OK UNDO %s %d\n", op, action.id);
}

#include "app.h"

void handle_class(Store *store, History *history, int argc, char **argv, char *out, int cap) {
    if (argc != 6) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    const char *ident = argv[1];
    const char *role = argv[2];
    if (!valid_id(ident)) {
        snprintf(out, (size_t)cap, "ERR ID");
        return;
    }
    if (!valid_role(role)) {
        snprintf(out, (size_t)cap, "ERR ROLE");
        return;
    }
    int power = 0;
    int cost = 0;
    int synergy = 0;
    if (!parse_int(argv[3], 0, 1000, &power) ||
        !parse_int(argv[4], 0, 1000, &cost) ||
        !parse_int(argv[5], 0, 200, &synergy)) {
        snprintf(out, (size_t)cap, "ERR RANGE");
        return;
    }
    ClassRec *old = store_get(store, ident);
    if (old == NULL) {
        if (store->count >= MAX_CLASSES) {
            snprintf(out, (size_t)cap, "ERR ROSTER_FULL");
            return;
        }
        ClassRec rec;
        strcpy(rec.id, ident);
        strcpy(rec.role, role);
        rec.power = power;
        rec.cost = cost;
        rec.synergy = synergy;
        store_put(store, &rec);
        history_push(history, "ADD", &rec, 0);
        snprintf(out, (size_t)cap, "OK ADD %s", ident);
        return;
    }
    ClassRec snapshot = *old;
    history_push(history, "UPDATE", &snapshot, 1);
    strcpy(old->role, role);
    old->power = power;
    old->cost = cost;
    old->synergy = synergy;
    snprintf(out, (size_t)cap, "OK UPDATE %s", ident);
}

void handle_remove(Store *store, History *history, int argc, char **argv, char *out, int cap) {
    if (argc != 2) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    }
    const char *ident = argv[1];
    if (!valid_id(ident)) {
        snprintf(out, (size_t)cap, "ERR ID");
        return;
    }
    ClassRec *old = store_get(store, ident);
    if (old == NULL) {
        snprintf(out, (size_t)cap, "ERR NOT_FOUND");
        return;
    }
    ClassRec snapshot = *old;
    history_push(history, "REMOVE", &snapshot, 1);
    store_remove(store, ident);
    snprintf(out, (size_t)cap, "OK REMOVE %s", ident);
}

int mutate(Store *store, History *history, int argc, char **argv, char *out, int cap) {
    if (strcmp(argv[0], "CLASS") == 0) {
        handle_class(store, history, argc, argv, out, cap);
        return 1;
    }
    if (strcmp(argv[0], "REMOVE") == 0) {
        handle_remove(store, history, argc, argv, out, cap);
        return 1;
    }
    if (strcmp(argv[0], "UNDO") == 0) {
        handle_undo(store, history, out, cap);
        return 1;
    }
    return 0;
}

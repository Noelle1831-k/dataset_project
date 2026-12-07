#include "app.h"

static int parse_num(const char *text, long long *out) {
    return parse_int(text, out);
}

void op_add(Store *store, char **args, int n, char *out) {
    if (n != 5 && n != 6) {
        copy_str(out, 64, "ERR ARG");
        return;
    }
    const char *uid = args[0];
    const char *name = args[1];
    const char *kind = args[2];
    const char *want = "ACTIVE";
    if (n == 6) {
        want = args[5];
        if (strcmp(want, "ACTIVE") != 0 && strcmp(want, "RESERVE") != 0) {
            copy_str(out, 64, "ERR ARG");
            return;
        }
    }
    if (!is_alpha_num(uid) || strlen(uid) > 16) {
        copy_str(out, 64, "ERR ARG");
        return;
    }
    if (!is_alpha_num(name) || strlen(name) > 16) {
        copy_str(out, 64, "ERR ARG");
        return;
    }
    if (!kind_ok(kind)) {
        copy_str(out, 64, "ERR ARG");
        return;
    }
    long long power = 0;
    long long cost = 0;
    if (!parse_num(args[3], &power) || !parse_num(args[4], &cost)) {
        copy_str(out, 64, "ERR ARG");
        return;
    }
    if (!in_range(power, 0, 1000) || !in_range(cost, 0, 1000000)) {
        copy_str(out, 64, "ERR RANGE");
        return;
    }
    if (store_index(store, uid) >= 0) {
        copy_str(out, 64, "ERR DUP");
        return;
    }
    if (cost > store->budget) {
        copy_str(out, 64, "ERR BUDGET");
        return;
    }
    store->budget -= cost;
    Unit unit;
    copy_str(unit.uid, ID_CAP, uid);
    copy_str(unit.name, ID_CAP, name);
    copy_str(unit.kind, WORD_CAP, kind);
    copy_str(unit.status, WORD_CAP, want);
    unit.power = power;
    unit.cost = cost;
    store_add(store, &unit);
    snprintf(out, 64, "OK ADD %s", uid);
}

void op_update(Store *store, char **args, int n, char *out) {
    if (n != 3) {
        copy_str(out, 64, "ERR ARG");
        return;
    }
    long long power = 0;
    long long cost = 0;
    if (!parse_num(args[1], &power) || !parse_num(args[2], &cost)) {
        copy_str(out, 64, "ERR ARG");
        return;
    }
    if (!in_range(power, 0, 1000) || !in_range(cost, 0, 1000000)) {
        copy_str(out, 64, "ERR RANGE");
        return;
    }
    Unit *unit = store_get(store, args[0]);
    if (unit == NULL) {
        copy_str(out, 64, "ERR NOENT");
        return;
    }
    if (strcmp(unit->status, "RETIRED") == 0) {
        copy_str(out, 64, "ERR STATE");
        return;
    }
    long long delta = cost - unit->cost;
    if (delta > store->budget) {
        copy_str(out, 64, "ERR BUDGET");
        return;
    }
    store->budget -= delta;
    unit->power = power;
    unit->cost = cost;
    snprintf(out, 64, "OK UPDATE %s", unit->uid);
}

void op_delete(Store *store, char **args, int n, char *out) {
    if (n != 1) {
        copy_str(out, 64, "ERR ARG");
        return;
    }
    Unit *unit = store_get(store, args[0]);
    if (unit == NULL) {
        copy_str(out, 64, "ERR NOENT");
        return;
    }
    char uid[ID_CAP];
    copy_str(uid, ID_CAP, unit->uid);
    long long refund = unit->cost;
    store_remove(store, uid);
    store->budget += refund;
    snprintf(out, 64, "OK DEL %s", uid);
}

long long advance_store(Store *store) {
    long long retired = 0;
    int i = 0;
    while (i < store->count) {
        Unit *unit = &store->units[i];
        i += 1;
        if (strcmp(unit->status, "ACTIVE") == 0) {
            if (unit->power < 1000) {
                unit->power += 1;
            }
        } else if (strcmp(unit->status, "RESERVE") == 0) {
            if (store->tick % 2 == 0) {
                if (unit->power < 1000) {
                    unit->power += 1;
                }
            } else if (store->budget >= 1) {
                store->budget -= 1;
            } else {
                store->budget = 0;
                copy_str(unit->status, WORD_CAP, "RETIRED");
                unit->power = 0;
                retired += 1;
            }
        }
    }
    return retired;
}

void op_step(Store *store, char **args, int n, char *out) {
    if (n != 1) {
        copy_str(out, 64, "ERR ARG");
        return;
    }
    long long step = 0;
    if (!parse_num(args[0], &step)) {
        copy_str(out, 64, "ERR ARG");
        return;
    }
    if (!in_range(step, 1, 1000)) {
        copy_str(out, 64, "ERR RANGE");
        return;
    }
    long long retired = 0;
    long long i = 0;
    while (i < step) {
        store->tick += 1;
        retired += advance_store(store);
        i += 1;
    }
    snprintf(out, 64, "OK STEP %lld %lld", step, retired);
}

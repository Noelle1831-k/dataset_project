#include "app.h"

void format_unit(const Unit *unit, char *out, size_t cap) {
    snprintf(out, cap, "UNIT %s %s %s %lld %lld %s",
             unit->uid, unit->name, unit->kind, unit->power, unit->cost, unit->status);
}

void op_list(Store *store, char **args, int n) {
    if (n > 1) {
        printf("ERR ARG\n");
        return;
    }
    const char *kind = NULL;
    if (n == 1) {
        kind = args[0];
        if (!kind_ok(kind)) {
            printf("ERR ARG\n");
            return;
        }
    }
    int shown = 0;
    int i = 0;
    while (i < store->count) {
        Unit *unit = &store->units[i];
        i += 1;
        if (strcmp(unit->status, "RETIRED") == 0) {
            continue;
        }
        if (kind != NULL && strcmp(unit->kind, kind) != 0) {
            continue;
        }
        char buf[128];
        format_unit(unit, buf, sizeof(buf));
        printf("%s\n", buf);
        shown += 1;
    }
    if (shown == 0) {
        printf("EMPTY\n");
    }
}

void op_query(Store *store, char **args, int n) {
    if (n != 1) {
        printf("ERR ARG\n");
        return;
    }
    Unit *unit = store_get(store, args[0]);
    if (unit == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    char buf[128];
    format_unit(unit, buf, sizeof(buf));
    printf("%s\n", buf);
}

#include "app.h"

void list_records(const Store *store, int argc, char **argv, char *out, int cap) {
    const char *role = NULL;
    if (argc == 2 && valid_role(argv[1])) {
        role = argv[1];
    } else if (argc > 2) {
        snprintf(out, (size_t)cap, "ERR SYNTAX");
        return;
    } else if (argc == 2) {
        snprintf(out, (size_t)cap, "ERR ROLE");
        return;
    }
    int chosen = 0;
    for (int index = 0; index < store->count; index += 1) {
        if (role == NULL || strcmp(store->items[index].role, role) == 0) {
            chosen += 1;
        }
    }
    int used = snprintf(out, (size_t)cap, "LIST %d", chosen);
    for (int index = 0; index < store->count; index += 1) {
        const ClassRec *rec = &store->items[index];
        if (role != NULL && strcmp(rec->role, role) != 0) {
            continue;
        }
        if (used < cap) {
            used += snprintf(out + used, (size_t)(cap - used), "\n- %s %s %d %d %d",
                             rec->id, rec->role, rec->power, rec->cost, rec->synergy);
        }
    }
}

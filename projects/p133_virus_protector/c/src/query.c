#include "app.h"

int select_status(const Store *store, int status, Threat *out, int capacity) {
    int selected = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (selected >= capacity) {
            break;
        }
        if (status == STATUS_ALL || store->records[i].status == status) {
            out[selected] = store->records[i];
            selected += 1;
        }
    }
    return selected;
}

void query_audit(const Store *store, int status, int limit, char *out, size_t capacity) {
    Threat selected[MAX_THREATS];
    int total = select_status(store, status, selected, MAX_THREATS);
    rank_threats(selected, total);
    int shown = total;
    apply_top_k(selected, &shown, limit);
    size_t used = 0;
    int written = snprintf(out, capacity, "AUDIT %d\n", total);
    if (written > 0) {
        used = (size_t)written;
    }
    for (int i = 0; i < shown; i += 1) {
        if (used >= capacity) {
            break;
        }
        written = snprintf(out + used, capacity - used, "THREAT %d %s %s %d %lld %s\n", i + 1,
                           selected[i].ident, selected[i].name, selected[i].severity,
                           selected[i].size, status_name(selected[i].status));
        if (written <= 0 || (size_t)written >= capacity - used) {
            break;
        }
        used += (size_t)written;
    }
}

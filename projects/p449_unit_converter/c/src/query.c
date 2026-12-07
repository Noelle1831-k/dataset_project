#include "app.h"

int query_select(Store *store, const char *dim, bool filtered, Unit *out, int cap) {
    int n = 0;
    int i = 0;
    while (i < store->count) {
        if (!filtered || strcmp(store->units[i].dim, dim) == 0) {
            if (n < cap) {
                out[n] = store->units[i];
                n += 1;
            }
        }
        i += 1;
    }
    sort_units(out, n);
    return n;
}

void format_unit(char *out, size_t cap, const Unit *u) {
    snprintf(out, cap, "%s:%s:%lld:%lld", u->name, u->dim, u->factor, u->offset);
}

void list_units(char *out, size_t cap, Store *store, const char *dim, bool filtered) {
    Unit rows[UNIT_CAP];
    int n = query_select(store, dim, filtered, rows, UNIT_CAP);
    snprintf(out, cap, "OK %d", n);
    int i = 0;
    while (i < n) {
        char piece[128];
        format_unit(piece, sizeof(piece), &rows[i]);
        buf_append(out, cap, " %s", piece);
        i += 1;
    }
}

int scan_factor(Store *store, const char *dim, long long low, long long high,
                Unit *hits, int cap) {
    Unit rows[UNIT_CAP];
    int n = query_select(store, dim, true, rows, UNIT_CAP);
    int found = 0;
    int i = 0;
    while (i < n) {
        if (rows[i].factor >= low && rows[i].factor <= high) {
            if (found < cap) {
                hits[found] = rows[i];
                found += 1;
            }
        }
        i += 1;
    }
    return found;
}

int count_matches(Store *store, const char *dim, long long low, long long high) {
    Unit rows[UNIT_CAP];
    int n = query_select(store, dim, true, rows, UNIT_CAP);
    int total = 0;
    int i = 0;
    while (i < n) {
        i += 1;
        if (rows[i - 1].factor < low) {
            continue;
        }
        if (rows[i - 1].factor > high) {
            continue;
        }
        total += 1;
    }
    return total;
}

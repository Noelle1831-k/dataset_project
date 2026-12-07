#include "app.h"

int entry_balance(const Entry *e) {
    if (strcmp(e->kind, "expense") == 0) {
        return e->amount - e->goal;
    }
    return e->amount;
}

void entry_copy(Entry *dst, const Entry *src) {
    memcpy(dst, src, sizeof(Entry));
}

void store_init(Store *st) {
    st->n = 0;
    st->hstart = 0;
    st->hcount = 0;
    st->seq = 0;
}

int store_count(const Store *st) {
    return st->n;
}

Entry *store_find(Store *st, const char *eid) {
    int i = 0;
    while (i < st->n) {
        if (strcmp(st->entries[i].eid, eid) == 0) {
            return &st->entries[i];
        }
        i += 1;
    }
    return NULL;
}

int store_has(const Store *st, const char *eid) {
    int i = 0;
    while (i < st->n) {
        if (strcmp(st->entries[i].eid, eid) == 0) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

int store_insert(Store *st, const Entry *e) {
    if (st->n >= MAX_ENTRIES) {
        return 0;
    }
    entry_copy(&st->entries[st->n], e);
    st->n += 1;
    st->seq += 1;
    return 1;
}

int store_remove(Store *st, const char *eid, Entry *out) {
    int i = 0;
    while (i < st->n) {
        if (strcmp(st->entries[i].eid, eid) == 0) {
            if (out != NULL) {
                entry_copy(out, &st->entries[i]);
            }
            int j = i;
            while (j + 1 < st->n) {
                entry_copy(&st->entries[j], &st->entries[j + 1]);
                j += 1;
            }
            st->n -= 1;
            st->seq += 1;
            return 1;
        }
        i += 1;
    }
    return 0;
}

static int cmp_entry_id(const void *a, const void *b) {
    const Entry *ea = (const Entry *)a;
    const Entry *eb = (const Entry *)b;
    return strcmp(ea->eid, eb->eid);
}

int store_sorted(Store *st, Entry *out, int cap) {
    int total = st->n;
    if (total > cap) {
        total = cap;
    }
    int i = 0;
    while (i < st->n && i < total) {
        entry_copy(&out[i], &st->entries[i]);
        i += 1;
    }
    qsort(out, (size_t)total, sizeof(Entry), cmp_entry_id);
    return total;
}

int store_by_category(Store *st, const char *cat, Entry *out, int cap) {
    Entry sorted[MAX_ENTRIES];
    int total = store_sorted(st, sorted, MAX_ENTRIES);
    int n = 0;
    int i = 0;
    while (i < total && n < cap) {
        if (strcmp(sorted[i].cat, cat) == 0) {
            entry_copy(&out[n], &sorted[i]);
            n += 1;
        }
        i += 1;
    }
    return n;
}

int store_expenses(Store *st, Entry *out, int cap) {
    Entry sorted[MAX_ENTRIES];
    int total = store_sorted(st, sorted, MAX_ENTRIES);
    int n = 0;
    int i = 0;
    while (i < total && n < cap) {
        if (strcmp(sorted[i].kind, "expense") == 0) {
            entry_copy(&out[n], &sorted[i]);
            n += 1;
        }
        i += 1;
    }
    return n;
}

int store_incomes(Store *st, Entry *out, int cap) {
    Entry sorted[MAX_ENTRIES];
    int total = store_sorted(st, sorted, MAX_ENTRIES);
    int n = 0;
    int i = 0;
    while (i < total && n < cap) {
        if (strcmp(sorted[i].kind, "income") == 0) {
            entry_copy(&out[n], &sorted[i]);
            n += 1;
        }
        i += 1;
    }
    return n;
}

void store_push_history(Store *st, const Record *rec) {
    if (st->hcount == MAX_HISTORY) {
        st->hstart = (st->hstart + 1) % MAX_HISTORY;
        st->hcount -= 1;
    }
    int idx = (st->hstart + st->hcount) % MAX_HISTORY;
    st->history[idx] = *rec;
    st->hcount += 1;
}

int store_pop_history(Store *st, Record *out) {
    if (st->hcount == 0) {
        return 0;
    }
    int idx = (st->hstart + st->hcount - 1) % MAX_HISTORY;
    *out = st->history[idx];
    st->hcount -= 1;
    return 1;
}

#include "app.h"

static int entry_vec_reserve(EntryVec *vec, int need) {
    if (need <= vec->capacity) {
        return 1;
    }
    int next = vec->capacity == 0 ? 8 : vec->capacity;
    while (next < need) {
        next = next * 2;
    }
    Entry *items = (Entry *)realloc(vec->items, (size_t)next * sizeof(Entry));
    if (items == NULL) {
        return 0;
    }
    vec->items = items;
    vec->capacity = next;
    return 1;
}

static void entry_copy(Entry *dst, const Entry *src) {
    dst->eid = src->eid;
    dst->amount = src->amount;
    dst->has_note = src->has_note;
    memcpy(dst->kind, src->kind, sizeof(dst->kind));
    memcpy(dst->category, src->category, sizeof(dst->category));
    memcpy(dst->note, src->note, sizeof(dst->note));
}

void store_init(Store *st) {
    st->rows.items = NULL;
    st->rows.count = 0;
    st->rows.capacity = 0;
    st->limit = 0;
    st->next_id = 1;
}

void store_free(Store *st) {
    free(st->rows.items);
    st->rows.items = NULL;
    st->rows.count = 0;
    st->rows.capacity = 0;
}

Entry *store_find(Store *st, int eid) {
    int i = 0;
    while (i < st->rows.count) {
        if (st->rows.items[i].eid == eid) {
            return &st->rows.items[i];
        }
        i += 1;
    }
    return NULL;
}

int store_find_index(Store *st, int eid) {
    for (int i = 0; i < st->rows.count; i += 1) {
        if (st->rows.items[i].eid == eid) {
            return i;
        }
    }
    return -1;
}

Entry *store_insert(Store *st, const char *kind, const char *category, int amount, int has_note, const char *note) {
    if (!entry_vec_reserve(&st->rows, st->rows.count + 1)) {
        return NULL;
    }
    Entry *slot = &st->rows.items[st->rows.count];
    slot->eid = st->next_id;
    slot->amount = amount;
    slot->has_note = has_note;
    snprintf(slot->kind, sizeof(slot->kind), "%s", kind);
    snprintf(slot->category, sizeof(slot->category), "%s", category);
    snprintf(slot->note, sizeof(slot->note), "%s", has_note ? note : "-");
    st->rows.count += 1;
    st->next_id += 1;
    return slot;
}

int store_remove_at(Store *st, int index) {
    if (index < 0 || index >= st->rows.count) {
        return 0;
    }
    for (int i = index; i + 1 < st->rows.count; i += 1) {
        entry_copy(&st->rows.items[i], &st->rows.items[i + 1]);
    }
    st->rows.count -= 1;
    return 1;
}

void store_snapshot(const Store *st, Snapshot *snap) {
    snap->rows.count = st->rows.count;
    snap->rows.capacity = st->rows.count;
    snap->limit = st->limit;
    snap->next_id = st->next_id;
    snap->rows.items = NULL;
    if (st->rows.count > 0) {
        snap->rows.items = (Entry *)malloc((size_t)st->rows.count * sizeof(Entry));
        if (snap->rows.items != NULL) {
            memcpy(snap->rows.items, st->rows.items, (size_t)st->rows.count * sizeof(Entry));
        } else {
            snap->rows.count = 0;
        }
    }
}

void snapshot_free(Snapshot *snap) {
    free(snap->rows.items);
    snap->rows.items = NULL;
    snap->rows.count = 0;
    snap->rows.capacity = 0;
}

void store_restore(Store *st, const Snapshot *snap) {
    if (!entry_vec_reserve(&st->rows, snap->rows.count)) {
        return;
    }
    if (snap->rows.count > 0) {
        memcpy(st->rows.items, snap->rows.items, (size_t)snap->rows.count * sizeof(Entry));
    }
    st->rows.count = snap->rows.count;
    st->limit = snap->limit;
    st->next_id = snap->next_id;
}

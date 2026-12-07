#include "app.h"

static void copy_field(char *dst, size_t cap, const char *src) {
    size_t len = strlen(src);
    if (len >= cap) {
        len = cap - 1;
    }
    memcpy(dst, src, len);
    dst[len] = '\0';
}

Character *make_character(Character *ch, const char *cid, const char *name,
                          const char *race, const char *klass) {
    if (ch == NULL) {
        return NULL;
    }
    copy_field(ch->cid, sizeof(ch->cid), cid);
    copy_field(ch->name, sizeof(ch->name), name);
    copy_field(ch->race, sizeof(ch->race), race);
    copy_field(ch->klass, sizeof(ch->klass), klass);
    ch->level = 1;
    ch->strv = 10;
    ch->dexv = 10;
    ch->intv = 10;
    ch->vitv = 10;
    ch->eqcount = 0;
    return ch;
}

void store_reset(Store *store, long long budget) {
    int i = 0;
    for (i = 0; i < store->count; i += 1) {
        free(store->items[i]);
    }
    free(store->items);
    store->items = NULL;
    store->count = 0;
    store->cap = 0;
    store->points = budget;
    store->total_created = 0;
    store->total_deleted = 0;
}

int store_index_of(Store *store, const char *cid) {
    int i = 0;
    for (i = 0; i < store->count; i += 1) {
        if (strcmp(store->items[i]->cid, cid) == 0) {
            return i;
        }
    }
    return -1;
}

Character *store_lookup(Store *store, const char *cid) {
    int pos = store_index_of(store, cid);
    if (pos < 0) {
        return NULL;
    }
    return store->items[pos];
}

static int store_reserve(Store *store) {
    int next = 0;
    Character **grown = NULL;
    if (store->count < store->cap) {
        return 1;
    }
    next = store->cap * 2;
    if (next < 8) {
        next = 8;
    }
    grown = (Character **)realloc(store->items,
                                  (size_t)next * sizeof(Character *));
    if (grown == NULL) {
        return 0;
    }
    store->items = grown;
    store->cap = next;
    return 1;
}

int store_add(Store *store, const Character *ch) {
    Character *copy = NULL;
    if (!store_reserve(store)) {
        return -1;
    }
    copy = (Character *)malloc(sizeof(Character));
    if (copy == NULL) {
        return -1;
    }
    *copy = *ch;
    store->items[store->count] = copy;
    store->count += 1;
    store->total_created += 1;
    return store->count - 1;
}

int store_remove_at(Store *store, int pos, Character *out) {
    int i = 0;
    if (pos < 0 || pos >= store->count) {
        return 0;
    }
    if (out != NULL) {
        *out = *(store->items[pos]);
    }
    free(store->items[pos]);
    for (i = pos; i < store->count - 1; i += 1) {
        store->items[i] = store->items[i + 1];
    }
    store->count -= 1;
    store->items[store->count] = NULL;
    store->total_deleted += 1;
    return 1;
}

int store_insert_at(Store *store, int pos, const Character *ch) {
    Character *copy = NULL;
    int slot = pos;
    int i = 0;
    if (!store_reserve(store)) {
        return 0;
    }
    if (slot < 0) {
        slot = 0;
    }
    if (slot > store->count) {
        slot = store->count;
    }
    copy = (Character *)malloc(sizeof(Character));
    if (copy == NULL) {
        return 0;
    }
    *copy = *ch;
    for (i = store->count; i > slot; i -= 1) {
        store->items[i] = store->items[i - 1];
    }
    store->items[slot] = copy;
    store->count += 1;
    return 1;
}

void store_free(Store *store) {
    int i = 0;
    for (i = 0; i < store->count; i += 1) {
        free(store->items[i]);
    }
    free(store->items);
    store->items = NULL;
    store->count = 0;
    store->cap = 0;
}

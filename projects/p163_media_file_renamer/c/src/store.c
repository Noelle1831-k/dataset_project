#include "app.h"

Media *find_media(Store *st, const char *id) {
    for (int i = 0; i < st->count; i++) {
        if (strcmp(st->items[i].id, id) == 0) {
            return &st->items[i];
        }
    }
    return NULL;
}

const char *name_owner(Store *st, const char *name, const char *skip_id) {
    for (int i = 0; i < st->count; i++) {
        Media *rec = &st->items[i];
        if (strcmp(rec->name, name) == 0) {
            if (skip_id == NULL || strcmp(rec->id, skip_id) != 0) {
                return rec->id;
            }
        }
    }
    return NULL;
}

bool insert_media(Store *st, const Media *rec, Reject *err) {
    if (st->count >= MAX_ITEMS) {
        raise_error(err, "FULL");
        return false;
    }
    st->items[st->count] = *rec;
    st->count += 1;
    return true;
}

bool remove_media(Store *st, const char *id) {
    for (int i = 0; i < st->count; i++) {
        if (strcmp(st->items[i].id, id) == 0) {
            for (int j = i; j + 1 < st->count; j++) {
                st->items[j] = st->items[j + 1];
            }
            st->count -= 1;
            return true;
        }
    }
    return false;
}

int sorted_items(Store *st, Media **out) {
    int n = 0;
    for (int i = 0; i < st->count; i++) {
        out[n] = &st->items[i];
        n += 1;
    }
    for (int i = 1; i < n; i++) {
        Media *key = out[i];
        int j = i - 1;
        while (j >= 0 && strcmp(out[j]->id, key->id) > 0) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = key;
    }
    return n;
}

int by_kind(Store *st, const char *kind, Media **out) {
    Media *pool[MAX_ITEMS];
    int total = sorted_items(st, pool);
    int n = 0;
    for (int i = 0; i < total; i++) {
        if (strcmp(kind, "ALL") == 0 || strcmp(pool[i]->kind, kind) == 0) {
            out[n] = pool[i];
            n += 1;
        }
    }
    return n;
}

int kind_count(Store *st, const char *kind) {
    int total = 0;
    for (int i = 0; i < st->count; i++) {
        if (strcmp(st->items[i].kind, kind) == 0) {
            total += 1;
        }
    }
    return total;
}

bool in_matched(Media **matches, int total, const char *id) {
    for (int i = 0; i < total; i++) {
        if (strcmp(matches[i]->id, id) == 0) {
            return true;
        }
    }
    return false;
}

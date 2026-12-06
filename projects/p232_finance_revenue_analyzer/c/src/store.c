#include "app.h"

void store_init(Store *st) {
    st->count = 0;
    st->hist_count = 0;
}

Source *store_find(Store *st, const char *id) {
    for (int i = 0; i < st->count; i += 1) {
        if (strcmp(st->sources[i].id, id) == 0) {
            return &st->sources[i];
        }
    }
    return NULL;
}

bool store_has(Store *st, const char *id) {
    return store_find(st, id) != NULL;
}

bool store_create(Store *st, const char *id, const char *category) {
    if (store_has(st, id)) {
        return false;
    }
    if (st->count >= MAX_SOURCES) {
        return false;
    }
    Source *source = &st->sources[st->count];
    copy_text(source->id, sizeof(source->id), id);
    copy_text(source->category, sizeof(source->category), category);
    source->target = 0;
    source->total = 0;
    source->count = 0;
    st->count += 1;
    return true;
}

bool store_remove(Store *st, const char *id) {
    for (int i = 0; i < st->count; i += 1) {
        if (strcmp(st->sources[i].id, id) == 0) {
            for (int j = i; j + 1 < st->count; j += 1) {
                st->sources[j] = st->sources[j + 1];
            }
            st->count -= 1;
            return true;
        }
    }
    return false;
}

int store_size(Store *st) {
    return st->count;
}

void store_push(Store *st, const UndoRec *rec) {
    if (st->hist_count >= MAX_HISTORY) {
        for (int i = 0; i + 1 < st->hist_count; i += 1) {
            st->history[i] = st->history[i + 1];
        }
        st->hist_count -= 1;
    }
    st->history[st->hist_count] = *rec;
    st->hist_count += 1;
}

bool store_pop(Store *st, UndoRec *out) {
    if (st->hist_count == 0) {
        return false;
    }
    st->hist_count -= 1;
    *out = st->history[st->hist_count];
    return true;
}

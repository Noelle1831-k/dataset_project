#include "app.h"

void note_render(const Note *note, char *out, size_t cap) {
    snprintf(out, cap, "NOTE %s %s %s %s %d %d", note->id, note->title,
             note->lang, note->topic, note->score, note->lines);
}

int store_init(Store *store, int capacity) {
    store->items = (Note *)malloc(sizeof(Note) * (size_t)capacity);
    if (store->items == NULL) {
        store->count = 0;
        store->capacity = 0;
        return 0;
    }
    store->count = 0;
    store->capacity = capacity;
    return 1;
}

void store_destroy(Store *store) {
    free(store->items);
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
}

Note *store_get(Store *store, const char *ident) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].id, ident) == 0) {
            return &store->items[index];
        }
        index += 1;
    }
    return NULL;
}

int store_count(const Store *store) {
    return store->count;
}

const char *store_add(Store *store, const Note *note) {
    if (store_get(store, note->id) != NULL) {
        return "EXISTS";
    }
    if (store->count >= store->capacity) {
        return "CAPACITY";
    }
    store->items[store->count] = *note;
    store->count += 1;
    return NULL;
}

int store_remove(Store *store, const char *ident, Note *out) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].id, ident) == 0) {
            if (out != NULL) {
                *out = store->items[index];
            }
            while (index + 1 < store->count) {
                store->items[index] = store->items[index + 1];
                index += 1;
            }
            store->count -= 1;
            return 1;
        }
        index += 1;
    }
    return 0;
}

int store_copy_all(const Store *store, Note *out, int max_count) {
    int limit = store->count;
    int index = 0;
    if (limit > max_count) {
        limit = max_count;
    }
    while (index < limit) {
        out[index] = store->items[index];
        index += 1;
    }
    return limit;
}

void store_language_counts(const Store *store, int *counts) {
    int lang_index = 0;
    int index = 0;
    while (lang_index < LANGUAGE_COUNT) {
        counts[lang_index] = 0;
        lang_index += 1;
    }
    while (index < store->count) {
        lang_index = 0;
        while (lang_index < LANGUAGE_COUNT) {
            if (strcmp(LANGS[lang_index], store->items[index].lang) == 0) {
                counts[lang_index] += 1;
            }
            lang_index += 1;
        }
        index += 1;
    }
}

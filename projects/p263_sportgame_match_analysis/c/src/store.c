#include "app.h"

void match_list_init(MatchList *list) {
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

bool match_list_push(MatchList *list, const Match *record) {
    if (list->count == list->capacity) {
        size_t next = list->capacity == 0 ? 8 : list->capacity * 2;
        Match *grown = realloc(list->items, next * sizeof(Match));
        if (grown == NULL) {
            return false;
        }
        list->items = grown;
        list->capacity = next;
    }
    list->items[list->count] = *record;
    list->count += 1;
    return true;
}

void match_list_free(MatchList *list) {
    free(list->items);
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

void store_init(Store *store) {
    match_list_init(&store->records);
}

void store_free(Store *store) {
    match_list_free(&store->records);
}

const char *store_add(Store *store, const Match *record) {
    if (store_get(store, record->id) != NULL) {
        return "EXISTS";
    }
    if (!match_list_push(&store->records, record)) {
        return "NOMEM";
    }
    return NULL;
}

const Match *store_get(const Store *store, const char *id) {
    for (size_t index = 0; index < store->records.count; ++index) {
        if (strcmp(store->records.items[index].id, id) == 0) {
            return &store->records.items[index];
        }
    }
    return NULL;
}

const char *store_replace(Store *store, const Match *record) {
    for (size_t index = 0; index < store->records.count; ++index) {
        if (strcmp(store->records.items[index].id, record->id) == 0) {
            store->records.items[index] = *record;
            return NULL;
        }
    }
    return "NOT_FOUND";
}

const char *store_remove(Store *store, const char *id) {
    for (size_t index = 0; index < store->records.count; ++index) {
        if (strcmp(store->records.items[index].id, id) == 0) {
            for (size_t move = index + 1; move < store->records.count; ++move) {
                store->records.items[move - 1] = store->records.items[move];
            }
            store->records.count -= 1;
            return NULL;
        }
    }
    return "NOT_FOUND";
}

const char *store_snapshot(const Store *store, MatchList *out) {
    for (size_t index = 0; index < store->records.count; ++index) {
        if (!match_list_push(out, &store->records.items[index])) {
            return "NOMEM";
        }
    }
    return NULL;
}

size_t store_size(const Store *store) {
    return store->records.count;
}

#include "app.h"

void store_init(Store *store) {
    store->capacity = 8;
    store->count = 0;
    store->items = (Document *)malloc((size_t)store->capacity * sizeof(Document));
}

void store_free(Store *store) {
    free(store->items);
    store->items = NULL;
    store->count = 0;
    store->capacity = 0;
}

int store_find(const Store *store, const char *doc_id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->items[index].id, doc_id) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Document *store_get(Store *store, const char *doc_id) {
    int index = store_find(store, doc_id);
    if (index < 0) {
        return NULL;
    }
    return &store->items[index];
}

bool store_contains(const Store *store, const char *doc_id) {
    return store_find(store, doc_id) >= 0;
}

bool store_add(Store *store, const Document *doc) {
    if (store->count >= store->capacity) {
        int next_capacity = store->capacity * 2 + 1;
        Document *next = (Document *)realloc(store->items,
                                             (size_t)next_capacity * sizeof(Document));
        if (next == NULL) {
            return false;
        }
        store->items = next;
        store->capacity = next_capacity;
    }
    store->items[store->count] = *doc;
    store->count += 1;
    return true;
}

void store_remove_at(Store *store, int index) {
    if (index < 0 || index >= store->count) {
        return;
    }
    if (index + 1 < store->count) {
        memmove(&store->items[index], &store->items[index + 1],
                (size_t)(store->count - index - 1) * sizeof(Document));
    }
    store->count -= 1;
}

bool store_snapshot(const Store *store, Snapshot *snapshot) {
    snapshot->count = store->count;
    snapshot->items = NULL;
    if (store->count > 0) {
        snapshot->items = (Document *)malloc((size_t)store->count * sizeof(Document));
        if (snapshot->items == NULL) {
            snapshot->count = 0;
            return false;
        }
        memcpy(snapshot->items, store->items, (size_t)store->count * sizeof(Document));
    }
    return true;
}

void snapshot_free(Snapshot *snapshot) {
    free(snapshot->items);
    snapshot->items = NULL;
    snapshot->count = 0;
}

void store_restore(Store *store, const Snapshot *snapshot) {
    if (snapshot->count > store->capacity) {
        int next_capacity = snapshot->count;
        Document *next = (Document *)realloc(store->items,
                                             (size_t)next_capacity * sizeof(Document));
        if (next == NULL) {
            return;
        }
        store->items = next;
        store->capacity = next_capacity;
    }
    if (snapshot->count > 0) {
        memcpy(store->items, snapshot->items, (size_t)snapshot->count * sizeof(Document));
    }
    store->count = snapshot->count;
}

const char *document_status(const Document *doc) {
    return doc->due >= AS_OF_DATE ? "ACTIVE" : "EXPIRED";
}

void document_format(const Document *doc, char *out, size_t cap) {
    snprintf(out, cap, "DOC %s %s %d %d %s %s", doc->id, type_name(doc->dtype),
             doc->amount, doc->due, doc->tag, document_status(doc));
}

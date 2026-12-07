#include "app.h"

void store_copy_text(char *dest, size_t size, const char *src) {
    size_t index = 0;
    if (size == 0) {
        return;
    }
    while (index + 1 < size && src[index] != '\0') {
        dest[index] = src[index];
        index += 1;
    }
    dest[index] = '\0';
}

void store_reset(Store *store, int cap) {
    store->cap = cap;
    store->class_count = 0;
    store->party_size = 0;
    store->history_count = 0;
}

void store_init(Store *store, int cap) {
    store_reset(store, cap);
}

ClassItem *store_find(Store *store, const char *cid) {
    for (int index = 0; index < store->class_count; index += 1) {
        if (strcmp(store->classes[index].cid, cid) == 0) {
            return &store->classes[index];
        }
    }
    return NULL;
}

int store_party_index(Store *store, const char *cid) {
    for (int index = 0; index < store->party_size; index += 1) {
        if (strcmp(store->party[index], cid) == 0) {
            return index;
        }
    }
    return -1;
}

bool store_add_class(Store *store, const ClassItem *item) {
    if (store->class_count >= MAX_CLASSES) {
        return false;
    }
    store->classes[store->class_count] = *item;
    store->class_count += 1;
    return true;
}

bool store_insert_party(Store *store, const char *cid, int index) {
    if (store->party_size >= store->cap) {
        return false;
    }
    int position = index;
    if (position < 0 || position > store->party_size) {
        position = store->party_size;
    }
    for (int slot = store->party_size; slot > position; slot -= 1) {
        store_copy_text(store->party[slot], CID_LEN, store->party[slot - 1]);
    }
    store_copy_text(store->party[position], CID_LEN, cid);
    store->party_size += 1;
    return true;
}

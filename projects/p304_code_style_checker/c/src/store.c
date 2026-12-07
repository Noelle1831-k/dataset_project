#include "app.h"

void app_code_copy(CodeFile *dst, const CodeFile *src) {
    *dst = *src;
}

bool app_store_init(Store *store, int capacity) {
    store->capacity = capacity;
    store->count = 0;
    store->records = (CodeFile **)malloc(sizeof(CodeFile *) * (size_t)capacity);
    if (store->records == NULL) {
        store->capacity = 0;
        return false;
    }
    return true;
}

void app_store_free(Store *store) {
    if (store->records == NULL) {
        return;
    }
    for (int index = 0; index < store->count; index += 1) {
        free(store->records[index]);
    }
    free(store->records);
    store->records = NULL;
    store->count = 0;
    store->capacity = 0;
}

int app_store_count(const Store *store) {
    return store->count;
}

CodeFile *app_store_get(Store *store, const char *file_id) {
    int low = 0;
    int high = store->count - 1;
    while (low <= high) {
        int middle = low + (high - low) / 2;
        int comparison = strcmp(store->records[middle]->file_id, file_id);
        if (comparison == 0) {
            return store->records[middle];
        }
        if (comparison < 0) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return NULL;
}

bool app_store_contains(const Store *store, const char *file_id) {
    int low = 0;
    int high = store->count - 1;
    while (low <= high) {
        int middle = low + (high - low) / 2;
        int comparison = strcmp(store->records[middle]->file_id, file_id);
        if (comparison == 0) {
            return true;
        }
        if (comparison < 0) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return false;
}

CodeFile *app_store_at(Store *store, int index) {
    if (index < 0 || index >= store->count) {
        return NULL;
    }
    return store->records[index];
}

bool app_store_add(Store *store, const CodeFile *record) {
    if (store->count >= store->capacity || app_store_contains(store, record->file_id)) {
        return false;
    }
    int position = 0;
    while (position < store->count && strcmp(store->records[position]->file_id, record->file_id) < 0) {
        position += 1;
    }
    CodeFile *copy = (CodeFile *)malloc(sizeof(CodeFile));
    if (copy == NULL) {
        return false;
    }
    app_code_copy(copy, record);
    for (int index = store->count; index > position; index -= 1) {
        store->records[index] = store->records[index - 1];
    }
    store->records[position] = copy;
    store->count += 1;
    return true;
}

bool app_store_remove(Store *store, const char *file_id) {
    int position = -1;
    for (int index = 0; index < store->count; index += 1) {
        if (strcmp(store->records[index]->file_id, file_id) == 0) {
            position = index;
            break;
        }
    }
    if (position < 0) {
        return false;
    }
    free(store->records[position]);
    for (int index = position + 1; index < store->count; index += 1) {
        store->records[index - 1] = store->records[index];
    }
    store->count -= 1;
    return true;
}

bool app_store_restore(Store *store, const CodeFile *record) {
    CodeFile *existing = app_store_get(store, record->file_id);
    if (existing != NULL) {
        app_code_copy(existing, record);
        return true;
    }
    return app_store_add(store, record);
}

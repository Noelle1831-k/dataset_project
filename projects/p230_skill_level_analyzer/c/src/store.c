#include "app.h"

void store_clear(Store *store) {
    store->count = 0;
    memset(store->items, 0, sizeof(store->items));
}

int store_has(const Store *store, int id) {
    for (int index = 0; index < store->count; index++) {
        if (store->items[index].id == id) {
            return 1;
        }
    }
    return 0;
}

int store_get(const Store *store, int id, Skill *out) {
    for (int index = 0; index < store->count; index++) {
        if (store->items[index].id == id) {
            *out = store->items[index];
            return 1;
        }
    }
    return 0;
}

int store_insert(Store *store, const Skill *record) {
    if (store->count >= MAX_SKILLS) {
        return 0;
    }
    if (store_has(store, record->id)) {
        return 0;
    }
    store->items[store->count] = *record;
    store->count += 1;
    return 1;
}

int store_replace(Store *store, const Skill *record) {
    for (int index = 0; index < store->count; index++) {
        if (store->items[index].id == record->id) {
            store->items[index] = *record;
            return 1;
        }
    }
    return 0;
}

int store_remove(Store *store, int id, Skill *out) {
    for (int index = 0; index < store->count; index++) {
        if (store->items[index].id == id) {
            *out = store->items[index];
            for (int scan = index; scan + 1 < store->count; scan++) {
                store->items[scan] = store->items[scan + 1];
            }
            store->count -= 1;
            return 1;
        }
    }
    return 0;
}

int store_size(const Store *store) {
    return store->count;
}

int parse_bounded(const char *text, int low, int high, int *out) {
    int value = 0;
    if (!parse_integer(text, &value)) {
        return 0;
    }
    if (value < low || value > high) {
        return fail_with("ERR RANGE");
    }
    *out = value;
    return 1;
}

int parse_name(const char *text, char *out, size_t capacity) {
    size_t length = strlen(text);
    if (length == 0 || (int)length > MAX_NAME || length >= capacity) {
        return fail_with("ERR ARG");
    }
    snprintf(out, capacity, "%s", text);
    return 1;
}

int parse_tier(const char *text, char *out, size_t capacity) {
    size_t length = strlen(text);
    if (length >= capacity) {
        return fail_with("ERR ARG");
    }
    for (size_t index = 0; index < length; index++) {
        out[index] = (char)toupper((unsigned char)text[index]);
    }
    out[length] = '\0';
    if (strcmp(out, "ALL") == 0 || strcmp(out, "NOVICE") == 0 || strcmp(out, "INTERMEDIATE") == 0 || strcmp(out, "ADVANCED") == 0 || strcmp(out, "EXPERT") == 0 || strcmp(out, "MASTER") == 0) {
        return 1;
    }
    return fail_with("ERR ARG");
}

const char *tier_name(int index) {
    static const char *names[5] = {"NOVICE", "INTERMEDIATE", "ADVANCED", "EXPERT", "MASTER"};
    if (index < 0 || index >= 5) {
        return names[0];
    }
    return names[index];
}

int require_count(int actual, int expected) {
    if (actual != expected) {
        return fail_with("ERR SYNTAX");
    }
    return 1;
}

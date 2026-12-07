#include "app.h"

static int query_compare(const void *left, const void *right) {
    const Character *a = (const Character *)left;
    const Character *b = (const Character *)right;
    if (a->power != b->power) {
        return a->power > b->power ? -1 : 1;
    }
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

int by_class(const Store *store, const char *cls, Character *out, int max_out) {
    int count = 0;
    int i = 0;
    if (!valid_class(cls)) {
        return 0;
    }
    while (i < store->count && count < max_out) {
        if (strcmp(store->roster[i].cls, cls) == 0) {
            out[count] = store->roster[i];
            count += 1;
        }
        i += 1;
    }
    qsort(out, (size_t)count, sizeof(Character), query_compare);
    return count;
}

int party_ids(const Store *store, int *out, int max_out) {
    int ids[MAX_PARTY];
    int n = store_party_sorted(store, ids, MAX_PARTY);
    int count = 0;
    int i = 0;
    while (i < n && count < max_out) {
        if (store_find(store, ids[i]) >= 0) {
            out[count] = ids[i];
            count += 1;
        }
        i += 1;
    }
    return count;
}

int query_kind(const TokenList *tokens, char *mode, char *cls) {
    if (tokens->count == 3 && strcmp(tokens->items[1], "CLASS") == 0) {
        if (!valid_class(tokens->items[2])) {
            return 0;
        }
        snprintf(mode, 16, "class");
        snprintf(cls, CLASS_LEN, "%s", tokens->items[2]);
        return 1;
    }
    if (tokens->count == 2 && strcmp(tokens->items[1], "PARTY") == 0) {
        snprintf(mode, 16, "party");
        cls[0] = '\0';
        return 2;
    }
    return 0;
}

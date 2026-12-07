#include "app.h"

bool precedes(const Pair *left, const Pair *right) {
    if (left->value != right->value) {
        return left->value > right->value;
    }
    if (strcmp(left->name, right->name) != 0) {
        return strcmp(left->name, right->name) < 0;
    }
    return false;
}

void sort_ranked(Pair *items, int n) {
    int i = 1;
    while (i < n) {
        Pair key = items[i];
        int j = i - 1;
        while (j >= 0 && precedes(&key, &items[j])) {
            items[j + 1] = items[j];
            j -= 1;
        }
        items[j + 1] = key;
        i += 1;
    }
}

int rank_top(Store *store, int k, Pair *out, int max) {
    if (k <= 0 || store->count == 0) {
        return 0;
    }
    Pair scratch[MAX_VARS];
    int total = store->count;
    int i = 0;
    while (i < total) {
        strncpy(scratch[i].name, store->vars[i].name, (size_t)NAME_LIMIT);
        scratch[i].name[NAME_LIMIT] = '\0';
        scratch[i].value = store->vars[i].value;
        i += 1;
    }
    sort_ranked(scratch, total);
    int n = k;
    if (n > total) {
        n = total;
    }
    if (n > max) {
        n = max;
    }
    i = 0;
    while (i < n) {
        out[i] = scratch[i];
        i += 1;
    }
    return n;
}

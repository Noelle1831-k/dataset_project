#include "app.h"

void history_init(History *h) {
    h->acts = NULL;
    h->count = 0;
    h->cap = 0;
}

void history_free(History *h) {
    free(h->acts);
    h->acts = NULL;
    h->count = 0;
    h->cap = 0;
}

void history_push(History *h, const Action *act) {
    if (h->count == h->cap) {
        int next = h->cap == 0 ? 8 : h->cap * 2;
        Action *arr = (Action *)realloc(h->acts, (size_t)next * sizeof(Action));
        if (arr == NULL) {
            return;
        }
        h->acts = arr;
        h->cap = next;
    }
    h->acts[h->count] = *act;
    h->count++;
    while (h->count > MAX_HISTORY) {
        int i = 0;
        while (i + 1 < h->count) {
            h->acts[i] = h->acts[i + 1];
            i++;
        }
        h->count--;
    }
}

int history_depth(History *h) {
    return h->count;
}

int history_undo(Store *st, History *h) {
    if (h->count == 0) {
        return 0;
    }
    Action act = h->acts[h->count - 1];
    h->count--;
    if (!mut_restore(st, &act)) {
        return 0;
    }
    return 1;
}

void history_clear(History *h) {
    h->count = 0;
}

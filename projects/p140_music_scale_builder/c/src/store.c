#include "app.h"

static int scale_id_cmp(const void *left, const void *right) {
    const Scale *a = (const Scale *)left;
    const Scale *b = (const Scale *)right;
    return strcmp(a->id, b->id);
}

void state_init(State *st) {
    st->nscales = 0;
}

Scale *store_find(State *st, const char *id) {
    for (int index = 0; index < st->nscales; index += 1) {
        if (strcmp(st->scales[index].id, id) == 0) {
            return &st->scales[index];
        }
    }
    return NULL;
}

void store_insert(State *st, const Scale *scale) {
    if (st->nscales >= MAX_SCALES) {
        return;
    }
    st->scales[st->nscales] = *scale;
    st->nscales += 1;
    qsort(st->scales, (size_t)st->nscales, sizeof(Scale), scale_id_cmp);
}

int scale_span(const Scale *s) {
    if (s->ndeg == 0) {
        return 0;
    }
    return 12 * (s->hi - s->lo) + s->deg[s->ndeg - 1] - s->deg[0];
}

void sort_degrees(Scale *s) {
    for (int index = 1; index < s->ndeg; index += 1) {
        int key = s->deg[index];
        int slot = index - 1;
        while (slot >= 0 && s->deg[slot] > key) {
            s->deg[slot + 1] = s->deg[slot];
            slot -= 1;
        }
        s->deg[slot + 1] = key;
    }
}

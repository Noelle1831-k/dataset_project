#include "app.h"

static int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    if (x < y) {
        return -1;
    }
    if (x > y) {
        return 1;
    }
    return 0;
}

void store_init(Store *st) {
    st->items = NULL;
    st->count = 0;
    st->cap = 0;
}

void store_free(Store *st) {
    int i = 0;
    while (i < st->count) {
        free(st->items[i].colors);
        st->items[i].colors = NULL;
        i += 1;
    }
    free(st->items);
    st->items = NULL;
    st->count = 0;
    st->cap = 0;
}

Palette *store_get(Store *st, int pid) {
    int i = 0;
    while (i < st->count) {
        if (st->items[i].id == pid) {
            return &st->items[i];
        }
        i += 1;
    }
    return NULL;
}

int store_exists(Store *st, int pid) {
    if (store_get(st, pid) == NULL) {
        return 0;
    }
    return 1;
}

static int store_reserve(Store *st, int need) {
    if (need <= st->cap) {
        return 1;
    }
    int cap = st->cap == 0 ? 8 : st->cap * 2;
    while (cap < need) {
        cap = cap * 2;
    }
    Palette *next = (Palette *)realloc(st->items, (size_t)cap * sizeof(Palette));
    if (next == NULL) {
        return 0;
    }
    st->items = next;
    st->cap = cap;
    return 1;
}

Palette *store_create(Store *st, int pid, const char *name, const char *cat) {
    if (!store_reserve(st, st->count + 1)) {
        return NULL;
    }
    Palette *pal = &st->items[st->count];
    memset(pal, 0, sizeof(Palette));
    pal->id = pid;
    snprintf(pal->name, NAME_LEN, "%s", name);
    snprintf(pal->cat, CAT_LEN, "%s", cat);
    st->count += 1;
    return pal;
}

int store_clone(const Store *src, Store *dst) {
    store_init(dst);
    if (src->count == 0) {
        return 1;
    }
    dst->items = (Palette *)calloc((size_t)src->count, sizeof(Palette));
    if (dst->items == NULL) {
        return 0;
    }
    dst->cap = src->count;
    int i = 0;
    while (i < src->count) {
        dst->items[i] = src->items[i];
        dst->items[i].colors = NULL;
        dst->items[i].cap = 0;
        dst->count = i + 1;
        if (src->items[i].count > 0) {
            int n = src->items[i].count;
            Color *buf = (Color *)malloc((size_t)n * sizeof(Color));
            if (buf == NULL) {
                return 0;
            }
            memcpy(buf, src->items[i].colors, (size_t)n * sizeof(Color));
            dst->items[i].colors = buf;
            dst->items[i].cap = n;
        }
        i += 1;
    }
    return 1;
}

int store_restore(Store *dst, const Store *src) {
    store_free(dst);
    return store_clone(src, dst);
}

int store_ids(Store *st, int *out, int max) {
    int n = st->count < max ? st->count : max;
    int i = 0;
    while (i < n) {
        out[i] = st->items[i].id;
        i += 1;
    }
    qsort(out, (size_t)n, sizeof(int), cmp_int);
    return n;
}

int color_push(Palette *pal, const Color *col) {
    if (pal->count >= pal->cap) {
        int cap = pal->cap == 0 ? 8 : pal->cap * 2;
        Color *next = (Color *)realloc(pal->colors, (size_t)cap * sizeof(Color));
        if (next == NULL) {
            return 0;
        }
        pal->colors = next;
        pal->cap = cap;
    }
    pal->colors[pal->count] = *col;
    pal->count += 1;
    return 1;
}

int color_make(const char *hex, const char *note, Color *out) {
    int r = 0;
    int g = 0;
    int b = 0;
    if (!parse_hex(hex, &r, &g, &b)) {
        return 0;
    }
    memset(out, 0, sizeof(Color));
    upper_copy(hex, out->hex, sizeof(out->hex));
    out->r = r;
    out->g = g;
    out->b = b;
    snprintf(out->note, NOTE_LEN, "%s", note);
    return 1;
}

#include "app.h"

void store_init(Store *st) {
    st->mods = NULL;
    st->count = 0;
    st->cap = 0;
    st->edges = NULL;
    st->edge_count = 0;
    st->edge_cap = 0;
}

void store_free(Store *st) {
    free(st->mods);
    free(st->edges);
    store_init(st);
}

static bool store_grow_mods(Store *st) {
    if (st->count < st->cap) {
        return true;
    }
    size_t ncap = st->cap == 0 ? 8 : st->cap * 2;
    Module *nm = (Module *)realloc(st->mods, ncap * sizeof(Module));
    if (nm == NULL) {
        return false;
    }
    st->mods = nm;
    st->cap = ncap;
    return true;
}

static bool store_grow_edges(Store *st) {
    if (st->edge_count < st->edge_cap) {
        return true;
    }
    size_t ncap = st->edge_cap == 0 ? 8 : st->edge_cap * 2;
    Edge *ne = (Edge *)realloc(st->edges, ncap * sizeof(Edge));
    if (ne == NULL) {
        return false;
    }
    st->edges = ne;
    st->edge_cap = ncap;
    return true;
}

int store_find(const Store *st, const char *id) {
    size_t lo = 0;
    size_t hi = st->count;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        int cmp = strcmp(st->mods[mid].id, id);
        if (cmp == 0) {
            return (int)mid;
        }
        if (cmp < 0) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return -1;
}

const Module *store_get(const Store *st, const char *id) {
    int idx = store_find(st, id);
    if (idx < 0) {
        return NULL;
    }
    return &st->mods[idx];
}

size_t store_count(const Store *st) {
    return st->count;
}

bool store_add(Store *st, const char *id, const char *name,
               const char *kind, long long lines) {
    if (!store_grow_mods(st)) {
        return false;
    }
    size_t pos = 0;
    while (pos < st->count && strcmp(st->mods[pos].id, id) < 0) {
        pos += 1;
    }
    if (pos < st->count) {
        memmove(&st->mods[pos + 1], &st->mods[pos],
                (st->count - pos) * sizeof(Module));
    }
    Module *m = &st->mods[pos];
    memset(m, 0, sizeof(Module));
    strncpy(m->id, id, IDENT_CAP - 1);
    strncpy(m->name, name, IDENT_CAP - 1);
    strncpy(m->kind, kind, KIND_CAP - 1);
    m->lines = lines;
    st->count += 1;
    return true;
}

void store_del(Store *st, const char *id) {
    int idx = store_find(st, id);
    if (idx < 0) {
        return;
    }
    size_t pos = (size_t)idx;
    if (pos + 1 < st->count) {
        memmove(&st->mods[pos], &st->mods[pos + 1],
                (st->count - pos - 1) * sizeof(Module));
    }
    st->count -= 1;
}

int store_edge_index(const Store *st, const char *from, const char *to) {
    size_t i = 0;
    while (i < st->edge_count) {
        if (strcmp(st->edges[i].from, from) == 0
                && strcmp(st->edges[i].to, to) == 0) {
            return (int)i;
        }
        i += 1;
    }
    return -1;
}

bool store_add_edge(Store *st, const char *from, const char *to) {
    if (!store_grow_edges(st)) {
        return false;
    }
    Edge *e = &st->edges[st->edge_count];
    memset(e, 0, sizeof(Edge));
    strncpy(e->from, from, IDENT_CAP - 1);
    strncpy(e->to, to, IDENT_CAP - 1);
    st->edge_count += 1;
    return true;
}

int store_drop_incident(Store *st, const char *mid) {
    size_t write = 0;
    size_t read = 0;
    int removed = 0;
    while (read < st->edge_count) {
        bool hit = strcmp(st->edges[read].from, mid) == 0
            || strcmp(st->edges[read].to, mid) == 0;
        if (hit) {
            removed += 1;
        } else {
            if (write != read) {
                st->edges[write] = st->edges[read];
            }
            write += 1;
        }
        read += 1;
    }
    st->edge_count = write;
    return removed;
}

Store *store_clone(const Store *st) {
    Store *copy = (Store *)malloc(sizeof(Store));
    if (copy == NULL) {
        return NULL;
    }
    store_init(copy);
    if (st->count > 0) {
        copy->mods = (Module *)malloc(st->count * sizeof(Module));
        if (copy->mods == NULL) {
            free(copy);
            return NULL;
        }
        memcpy(copy->mods, st->mods, st->count * sizeof(Module));
        copy->count = st->count;
        copy->cap = st->count;
    }
    if (st->edge_count > 0) {
        copy->edges = (Edge *)malloc(st->edge_count * sizeof(Edge));
        if (copy->edges == NULL) {
            free(copy->mods);
            free(copy);
            return NULL;
        }
        memcpy(copy->edges, st->edges, st->edge_count * sizeof(Edge));
        copy->edge_count = st->edge_count;
        copy->edge_cap = st->edge_count;
    }
    return copy;
}

void store_move(Store *dst, Store *src) {
    free(dst->mods);
    free(dst->edges);
    *dst = *src;
    store_init(src);
}

#include "common.h"

static unsigned hash_id(const char *id) {
    unsigned value = 5381u;
    for (const char *p = id; *p != '\0'; ++p) {
        value = value * 33u + (unsigned)(unsigned char)*p;
    }
    return value % IDX_SLOTS;
}

static int find_slot(const Registry *reg, const char *id) {
    unsigned slot = hash_id(id);
    for (int probe = 0; probe < IDX_SLOTS; ++probe) {
        const int stored = reg->slots[slot];
        if (stored == 0) {
            return -1;
        }
        if (strcmp(reg->items[stored - 1].id, id) == 0) {
            return stored - 1;
        }
        slot = (slot + 1u) % IDX_SLOTS;
    }
    return -1;
}

static void index_insert(Registry *reg, int index) {
    unsigned slot = hash_id(reg->items[index].id);
    for (int probe = 0; probe < IDX_SLOTS; ++probe) {
        if (reg->slots[slot] == 0) {
            reg->slots[slot] = index + 1;
            return;
        }
        slot = (slot + 1u) % IDX_SLOTS;
    }
}

static bool reserve_items(Registry *reg, int needed) {
    if (needed <= reg->cap) {
        return true;
    }
    int cap = reg->cap == 0 ? 8 : reg->cap;
    while (cap < needed) {
        cap *= 2;
    }
    Element *grown = (Element *)realloc(reg->items, (size_t)cap * sizeof(Element));
    if (grown == NULL) {
        return false;
    }
    reg->items = grown;
    reg->cap = cap;
    return true;
}

static bool reserve_edges(Registry *reg, int needed) {
    if (needed <= reg->edge_cap) {
        return true;
    }
    int cap = reg->edge_cap == 0 ? 8 : reg->edge_cap;
    while (cap < needed) {
        cap *= 2;
    }
    Edge *grown = (Edge *)realloc(reg->edges, (size_t)cap * sizeof(Edge));
    if (grown == NULL) {
        return false;
    }
    reg->edges = grown;
    reg->edge_cap = cap;
    return true;
}

static StatusCode append_raw(Registry *reg, const Element *element) {
    if (reg->count >= IDX_SLOTS || !reserve_items(reg, reg->count + 1)) {
        return ST_INTERNAL;
    }
    reg->items[reg->count] = *element;
    index_insert(reg, reg->count);
    reg->count += 1;
    return ST_OK;
}

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
    reg->slots = (int *)calloc(IDX_SLOTS, sizeof(int));
}

void reg_free(Registry *reg) {
    free(reg->items);
    free(reg->edges);
    free(reg->slots);
    memset(reg, 0, sizeof(*reg));
}

StatusCode reg_add(Registry *reg, const Element *element) {
    if (find_slot(reg, element->id) >= 0) {
        return ST_DUP_ID;
    }
    return append_raw(reg, element);
}

bool reg_has(Registry *reg, const char *id) {
    return find_slot(reg, id) >= 0;
}

StatusCode reg_get(Registry *reg, const char *id, Element **out) {
    const int index = find_slot(reg, id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    *out = &reg->items[index];
    return ST_OK;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

int reg_edge_count(const Registry *reg) {
    return reg->edge_count;
}

StatusCode reg_link(Registry *reg, const char *source, const char *target,
                    const char *label) {
    if (find_slot(reg, source) < 0 || find_slot(reg, target) < 0) {
        return ST_NOT_FOUND;
    }
    if (strcmp(source, target) == 0) {
        return ST_BAD_ARG;
    }
    for (int index = 0; index < reg->edge_count; ++index) {
        const Edge *edge = &reg->edges[index];
        if (strcmp(edge->from, source) == 0 && strcmp(edge->to, target) == 0 &&
            strcmp(edge->label, label) == 0) {
            return ST_DUP_EDGE;
        }
    }
    if (!reserve_edges(reg, reg->edge_count + 1)) {
        return ST_INTERNAL;
    }
    Edge *edge = &reg->edges[reg->edge_count];
    snprintf(edge->from, ID_CAP, "%s", source);
    snprintf(edge->to, ID_CAP, "%s", target);
    snprintf(edge->label, LABEL_CAP, "%s", label);
    reg->edge_count += 1;
    return ST_OK;
}

int reg_outgoing(const Registry *reg, const char *id, Edge *out, int max) {
    int written = 0;
    for (int index = 0; index < reg->edge_count; ++index) {
        const Edge *edge = &reg->edges[index];
        if (strcmp(edge->from, id) == 0 && written < max) {
            out[written] = *edge;
            written += 1;
        }
    }
    return written;
}

StatusCode reg_snapshot(const Registry *reg, Snapshot *snap) {
    memset(snap, 0, sizeof(*snap));
    snap->rev = reg->rev;
    snap->count = reg->count;
    if (reg->count > 0) {
        snap->items = (Element *)malloc((size_t)reg->count * sizeof(Element));
        if (snap->items == NULL) {
            return ST_INTERNAL;
        }
        memcpy(snap->items, reg->items, (size_t)reg->count * sizeof(Element));
    }
    snap->edge_count = reg->edge_count;
    if (reg->edge_count > 0) {
        snap->edges = (Edge *)malloc((size_t)reg->edge_count * sizeof(Edge));
        if (snap->edges == NULL) {
            snap_free(snap);
            return ST_INTERNAL;
        }
        memcpy(snap->edges, reg->edges, (size_t)reg->edge_count * sizeof(Edge));
    }
    return ST_OK;
}

void snap_free(Snapshot *snap) {
    free(snap->items);
    free(snap->edges);
    memset(snap, 0, sizeof(*snap));
}

void reg_restore(Registry *reg, const Snapshot *snap) {
    memset(reg->slots, 0, IDX_SLOTS * sizeof(int));
    reg->count = 0;
    reg->edge_count = 0;
    for (int index = 0; index < snap->count; ++index) {
        if (append_raw(reg, &snap->items[index]) != ST_OK) {
            return;
        }
    }
    for (int index = 0; index < snap->edge_count; ++index) {
        if (reserve_edges(reg, reg->edge_count + 1)) {
            reg->edges[reg->edge_count] = snap->edges[index];
            reg->edge_count += 1;
        }
    }
    reg->rev = snap->rev;
}

void reg_totals(const Registry *reg, int *element_count, int *edge_count,
                int64_t *area) {
    int64_t covered = 0;
    for (int index = 0; index < reg->count; ++index) {
        covered += (int64_t)reg->items[index].w * reg->items[index].h;
    }
    *element_count = reg->count;
    *edge_count = reg->edge_count;
    *area = covered;
}

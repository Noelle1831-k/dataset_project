#include "common.h"

static int reg_grow(Registry *reg, int need, CliError *err) {
    if (need <= reg->capacity) {
        return 1;
    }
    int next = reg->capacity > 0 ? reg->capacity : 4;
    while (next < need) {
        next *= 2;
    }
    DomNode *grown = (DomNode *)realloc(reg->nodes, (size_t)next * sizeof(DomNode));
    if (grown == NULL) {
        lex_fail(err, "ARGS", "memory");
        return 0;
    }
    reg->nodes = grown;
    reg->capacity = next;
    return 1;
}

void reg_init(Registry *reg) {
    reg->nodes = NULL;
    reg->count = 0;
    reg->capacity = 0;
}

void reg_destroy(Registry *reg) {
    free(reg->nodes);
    reg->nodes = NULL;
    reg->count = 0;
    reg->capacity = 0;
}

int reg_find(const Registry *reg, const char *ident) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->nodes[index].ident, ident) == 0) {
            return index;
        }
    }
    return -1;
}

int reg_exists(const Registry *reg, const char *ident) {
    return reg_find(reg, ident) >= 0;
}

const DomNode *reg_node_at(const Registry *reg, int index) {
    return &reg->nodes[index];
}

int reg_add(Registry *reg, const DomNode *node, CliError *err) {
    if (reg_exists(reg, node->ident)) {
        lex_fail(err, "DUPLICATE", node->ident);
        return 0;
    }
    if (!reg_grow(reg, reg->count + 1, err)) {
        return 0;
    }
    reg->nodes[reg->count++] = *node;
    return 1;
}

int reg_replace(Registry *reg, const DomNode *node, CliError *err) {
    int index = reg_find(reg, node->ident);
    if (index < 0) {
        lex_fail(err, "NOT_FOUND", node->ident);
        return 0;
    }
    reg->nodes[index] = *node;
    return 1;
}

int reg_remove(Registry *reg, const char *ident, CliError *err) {
    int index = reg_find(reg, ident);
    if (index < 0) {
        lex_fail(err, "NOT_FOUND", ident);
        return 0;
    }
    if (index + 1 < reg->count) {
        memmove(&reg->nodes[index], &reg->nodes[index + 1],
                (size_t)(reg->count - index - 1) * sizeof(DomNode));
    }
    reg->count--;
    return 1;
}

int reg_direct_count(const Registry *reg, const char *ident) {
    int count = 0;
    for (int index = 0; index < reg->count; index++) {
        for (int dep = 0; dep < reg->nodes[index].dep_count; dep++) {
            if (strcmp(reg->nodes[index].deps[dep], ident) == 0) {
                count++;
            }
        }
    }
    return count;
}

static int cmp_ident(const void *left, const void *right) {
    const char *left_text = (const char *)left;
    const char *right_text = (const char *)right;
    return strcmp(left_text, right_text);
}

int reg_direct_list(const Registry *reg, const char *ident,
                    char out[][DOM_ID_MAX + 1], int cap, int *out_count) {
    int count = 0;
    for (int index = 0; index < reg->count; index++) {
        for (int dep = 0; dep < reg->nodes[index].dep_count; dep++) {
            if (strcmp(reg->nodes[index].deps[dep], ident) == 0 &&
                count < cap) {
                snprintf(out[count], DOM_ID_MAX + 1, "%s",
                         reg->nodes[index].ident);
                count++;
            }
        }
    }
    qsort(out, (size_t)count, sizeof(out[0]), cmp_ident);
    *out_count = count;
    return 1;
}

int64_t reg_edges(const Registry *reg) {
    return dom_edge_total(reg->nodes, reg->count);
}

int reg_snapshot(const Registry *reg, Snapshot *out, CliError *err) {
    out->nodes = NULL;
    out->count = reg->count;
    if (reg->count == 0) {
        return 1;
    }
    out->nodes = (DomNode *)malloc((size_t)reg->count * sizeof(DomNode));
    if (out->nodes == NULL) {
        lex_fail(err, "ARGS", "memory");
        return 0;
    }
    memcpy(out->nodes, reg->nodes, (size_t)reg->count * sizeof(DomNode));
    return 1;
}

int reg_restore(Registry *reg, const Snapshot *snapshot, CliError *err) {
    DomNode *fresh = NULL;
    if (snapshot->count > 0) {
        fresh = (DomNode *)malloc((size_t)snapshot->count * sizeof(DomNode));
        if (fresh == NULL) {
            lex_fail(err, "ARGS", "memory");
            return 0;
        }
        memcpy(fresh, snapshot->nodes, (size_t)snapshot->count * sizeof(DomNode));
    }
    free(reg->nodes);
    reg->nodes = fresh;
    reg->count = snapshot->count;
    reg->capacity = snapshot->count;
    return 1;
}

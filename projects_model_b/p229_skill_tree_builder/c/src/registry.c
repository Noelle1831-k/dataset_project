#include "common.h"

void reg_init(Registry *reg) {
    reg->count = 0;
}

Node *reg_find(Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->nodes[i].id, id) == 0) {
            return &reg->nodes[i];
        }
    }
    return NULL;
}

const Node *reg_find_const(const Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->nodes[i].id, id) == 0) {
            return &reg->nodes[i];
        }
    }
    return NULL;
}

bool reg_add(Registry *reg, const Node *node) {
    if (reg->count >= MAX_NODES) {
        return false;
    }
    reg->nodes[reg->count] = *node;
    reg->count++;
    return true;
}

int64_t reg_total_spent(const Registry *reg) {
    int64_t total = 0;
    for (int i = 0; i < reg->count; i++) {
        total += (int64_t)reg->nodes[i].ranks * reg->nodes[i].cost;
    }
    return total;
}

StatusCounts reg_status_counts(const Registry *reg) {
    StatusCounts counts;
    memset(&counts, 0, sizeof(counts));
    for (int i = 0; i < reg->count; i++) {
        const Node *node = &reg->nodes[i];
        const Node *parent = node->prereq[0] == '\0' ? NULL : reg_find_const(reg, node->prereq);
        const char *status = dom_status(node, parent);
        if (strcmp(status, "maxed") == 0) {
            counts.maxed++;
        } else if (strcmp(status, "learned") == 0) {
            counts.learned++;
        } else if (strcmp(status, "locked") == 0) {
            counts.locked++;
        } else {
            counts.available++;
        }
    }
    return counts;
}

void reg_load(Registry *reg, const GameState *state) {
    reg->count = state->node_count;
    if (reg->count > 0) {
        memcpy(reg->nodes, state->nodes, sizeof(Node) * (size_t)reg->count);
    }
}

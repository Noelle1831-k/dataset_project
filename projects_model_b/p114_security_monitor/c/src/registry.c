#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
}

StatusCode reg_add(Registry *registry, const Node *node) {
    if (registry->count >= MAX_NODES) {
        return ST_LIMIT;
    }
    registry->nodes[registry->count] = *node;
    registry->count += 1;
    return ST_OK;
}

Node *reg_get(Registry *registry, const char *node_id) {
    for (int index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->nodes[index].id, node_id) == 0) {
            return &registry->nodes[index];
        }
    }
    return NULL;
}

int reg_remove(Registry *registry, const char *node_id) {
    for (int index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->nodes[index].id, node_id) == 0) {
            for (int move = index; move + 1 < registry->count; move += 1) {
                registry->nodes[move] = registry->nodes[move + 1];
            }
            registry->count -= 1;
            return 1;
        }
    }
    return 0;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

int reg_copy(const Registry *registry, Node *out, int capacity) {
    int count = registry->count < capacity ? registry->count : capacity;
    for (int index = 0; index < count; index += 1) {
        out[index] = registry->nodes[index];
    }
    return count;
}

Snapshot reg_snapshot(const Registry *registry) {
    Snapshot snapshot;
    snapshot.count = registry->count;
    snapshot.nodes = NULL;
    if (snapshot.count > 0) {
        size_t bytes = (size_t)snapshot.count * sizeof(Node);
        snapshot.nodes = (Node *)malloc(bytes);
        if (snapshot.nodes == NULL) {
            snapshot.count = -1;
        } else {
            memcpy(snapshot.nodes, registry->nodes, bytes);
        }
    }
    return snapshot;
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    registry->count = snapshot->count;
    if (snapshot->count > 0 && snapshot->nodes != NULL) {
        memcpy(registry->nodes, snapshot->nodes, (size_t)snapshot->count * sizeof(Node));
    }
}

void reg_dispose_snapshot(Snapshot *snapshot) {
    free(snapshot->nodes);
    snapshot->nodes = NULL;
    snapshot->count = 0;
}

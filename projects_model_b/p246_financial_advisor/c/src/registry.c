#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
}

StatusCode reg_add(Registry *registry, const Client *client) {
    if (registry->count >= MAX_CLIENTS) {
        return ST_BAD_ARG;
    }
    registry->items[registry->count] = *client;
    registry->count += 1;
    return ST_OK;
}

Client *reg_find(Registry *registry, const char *cid) {
    for (int i = 0; i < registry->count; i += 1) {
        if (strcmp(registry->items[i].cid, cid) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

void reg_snapshot(const Registry *registry, Registry *out) {
    *out = *registry;
}

void reg_restore(Registry *registry, const Registry *snapshot) {
    *registry = *snapshot;
}

int reg_ordered(Registry *registry, Client **out, int max_clients) {
    int count = registry->count;
    if (count > max_clients) {
        count = max_clients;
    }
    for (int i = 0; i < count; i += 1) {
        out[i] = &registry->items[i];
    }
    for (int i = 1; i < count; i += 1) {
        Client *key = out[i];
        int j = i - 1;
        while (j >= 0 && strcmp(out[j]->cid, key->cid) > 0) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = key;
    }
    return count;
}

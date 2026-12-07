#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
    registry->seq = 0;
}

Layer *reg_find(Registry *registry, const char *id) {
    int index = 0;
    while (index < registry->count) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
        index += 1;
    }
    return NULL;
}

bool reg_add(Registry *registry, const Layer *layer) {
    if (registry->count >= MAX_LAYERS) {
        return false;
    }
    if (reg_find(registry, layer->id) != NULL) {
        return false;
    }
    registry->items[registry->count] = *layer;
    registry->count += 1;
    return true;
}

bool reg_drop(Registry *registry, const char *id) {
    int index = 0;
    while (index < registry->count) {
        if (strcmp(registry->items[index].id, id) == 0) {
            int tail = registry->count - index - 1;
            if (tail > 0) {
                memmove(&registry->items[index], &registry->items[index + 1],
                        (size_t)tail * sizeof(Layer));
            }
            registry->count -= 1;
            return true;
        }
        index += 1;
    }
    return false;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

int reg_live_count(const Registry *registry) {
    int live = 0;
    int index = 0;
    while (index < registry->count) {
        if (dom_is_live(&registry->items[index])) {
            live += 1;
        }
        index += 1;
    }
    return live;
}

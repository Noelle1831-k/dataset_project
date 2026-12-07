#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof *registry);
}

int reg_find(const Registry *registry, int64_t event_id) {
    for (int i = 0; i < registry->count; ++i) {
        if (registry->items[i].id == event_id) {
            return i;
        }
    }
    return -1;
}

bool reg_contains(const Registry *registry, int64_t event_id) {
    return reg_find(registry, event_id) >= 0;
}

bool reg_get(const Registry *registry, int64_t event_id, Event *out) {
    int index = reg_find(registry, event_id);
    if (index < 0) {
        return false;
    }
    *out = registry->items[index];
    return true;
}

bool reg_add(Registry *registry, const Event *event) {
    if (registry->count >= MAX_EVENTS) {
        return false;
    }
    registry->items[registry->count++] = *event;
    return true;
}

bool reg_replace(Registry *registry, const Event *event) {
    int index = reg_find(registry, event->id);
    if (index < 0) {
        return false;
    }
    registry->items[index] = *event;
    return true;
}

bool reg_remove(Registry *registry, int64_t event_id) {
    int index = reg_find(registry, event_id);
    if (index < 0) {
        return false;
    }
    for (int i = index + 1; i < registry->count; ++i) {
        registry->items[i - 1] = registry->items[i];
    }
    registry->count -= 1;
    return true;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

int64_t reg_total_beats(const Registry *registry) {
    int64_t total = 0;
    for (int i = 0; i < registry->count; ++i) {
        total += registry->items[i].beats;
    }
    return total;
}

int reg_ordered(const Registry *registry, Event *out) {
    for (int i = 0; i < registry->count; ++i) {
        out[i] = registry->items[i];
    }
    for (int i = 1; i < registry->count; ++i) {
        Event key = out[i];
        int j = i - 1;
        while (j >= 0 && out[j].id > key.id) {
            out[j + 1] = out[j];
            --j;
        }
        out[j + 1] = key;
    }
    return registry->count;
}

void reg_snapshot(const Registry *registry, Registry *out) {
    *out = *registry;
}

void reg_restore(Registry *registry, const Registry *snapshot) {
    *registry = *snapshot;
}

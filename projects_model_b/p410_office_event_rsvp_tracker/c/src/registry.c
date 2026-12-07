#include "common.h"

void reg_init(Registry *registry) {
    registry->n = 0;
    registry->seq = 0;
}

Event *reg_find(Registry *registry, const char *id) {
    for (int index = 0; index < registry->n; index++) {
        if (strcmp(registry->events[index].id, id) == 0) {
            return &registry->events[index];
        }
    }
    return NULL;
}

StatusCode reg_create(Registry *registry, const char *id, int64_t capacity) {
    if (reg_find(registry, id) != NULL) {
        return ST_EXISTS;
    }
    if (registry->n >= MAX_EVENTS) {
        return ST_FULL;
    }
    registry->seq++;
    Event *event = &registry->events[registry->n++];
    dom_make_event(event, id, capacity, registry->seq);
    return ST_OK;
}

void reg_put(Registry *registry, const Event *event) {
    Event *existing = reg_find(registry, event->id);
    if (existing != NULL) {
        *existing = *event;
        return;
    }
    if (registry->n < MAX_EVENTS) {
        registry->events[registry->n++] = *event;
    }
}

bool reg_remove(Registry *registry, const char *id) {
    for (int index = 0; index < registry->n; index++) {
        if (strcmp(registry->events[index].id, id) == 0) {
            if (index + 1 < registry->n) {
                memmove(&registry->events[index], &registry->events[index + 1],
                        sizeof(Event) * (size_t)(registry->n - index - 1));
            }
            registry->n--;
            return true;
        }
    }
    return false;
}

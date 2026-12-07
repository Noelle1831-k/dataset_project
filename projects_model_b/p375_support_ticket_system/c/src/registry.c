#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
    registry->revision = 0;
}

Ticket *reg_find(Registry *registry, const char *ticket_id) {
    size_t index;
    if (ticket_id == NULL) {
        return NULL;
    }
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].ticket_id, ticket_id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

void reg_add(Registry *registry, const Ticket *ticket) {
    if (registry->count < REG_CAP) {
        registry->items[registry->count++] = *ticket;
        registry->revision += 1;
    }
}

void reg_put(Registry *registry, const Ticket *ticket) {
    Ticket *existing = reg_find(registry, ticket->ticket_id);
    if (existing != NULL) {
        *existing = *ticket;
        registry->revision += 1;
    } else {
        reg_add(registry, ticket);
    }
}

bool reg_erase(Registry *registry, const char *ticket_id) {
    size_t index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].ticket_id, ticket_id) == 0) {
            memmove(&registry->items[index], &registry->items[index + 1],
                    (registry->count - index - 1) * sizeof(Ticket));
            registry->count -= 1;
            return true;
        }
    }
    return false;
}

const Ticket *reg_at(const Registry *registry, size_t index) {
    if (index >= registry->count) {
        return NULL;
    }
    return &registry->items[index];
}

size_t reg_size(const Registry *registry) {
    return registry->count;
}

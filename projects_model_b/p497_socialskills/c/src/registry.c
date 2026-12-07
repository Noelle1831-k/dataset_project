#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
    memset(registry->items, 0, sizeof(registry->items));
}

int reg_find(const Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) return index;
    }
    return -1;
}

bool reg_add(Registry *registry, const Member *member) {
    if (registry->count >= REG_CAP || reg_find(registry, member->id) >= 0) return false;
    registry->items[registry->count] = *member;
    registry->count += 1;
    return true;
}

void reg_snapshot(const Registry *registry, Frame *frame) {
    frame->count = registry->count;
    memcpy(frame->items, registry->items, sizeof(Member) * (size_t)registry->count);
}

void reg_restore(Registry *registry, const Frame *frame) {
    registry->count = frame->count;
    memcpy(registry->items, frame->items, sizeof(Member) * (size_t)frame->count);
}

int reg_size(const Registry *registry) {
    return registry->count;
}

void reg_totals(const Registry *registry, int64_t *sessions, int64_t *points) {
    int64_t session_total = 0;
    int64_t point_total = 0;
    for (int index = 0; index < registry->count; ++index) {
        session_total += registry->items[index].sessions;
        point_total += dom_total(&registry->items[index]);
    }
    *sessions = session_total;
    *points = point_total;
}

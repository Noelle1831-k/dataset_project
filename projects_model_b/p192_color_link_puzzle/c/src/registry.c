#include "common.h"

static int compare_seq(const void *left, const void *right) {
    const Link *a = (const Link *)left;
    const Link *b = (const Link *)right;
    return a->seq - b->seq;
}

void reg_reset(Registry *registry) {
    registry->count = 0;
    registry->next_seq = 1;
}

StatusCode reg_add(Registry *registry, int color, int size, int64_t score, int combo, Link *out) {
    if (registry->count >= MAX_LINKS) return ST_LIMIT;
    Link link = dom_link(registry->next_seq, color, size, score, combo);
    registry->links[registry->count] = link;
    registry->count += 1;
    registry->next_seq += 1;
    *out = link;
    return ST_OK;
}

StatusCode reg_get(Registry *registry, const char *id, Link **out) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->links[i].id, id) == 0) {
            *out = &registry->links[i];
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

void reg_remove_last(Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->links[i].id, id) == 0) {
            for (int j = i; j + 1 < registry->count; ++j) {
                registry->links[j] = registry->links[j + 1];
            }
            registry->count -= 1;
            break;
        }
    }
    if (registry->next_seq > 1) registry->next_seq -= 1;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

int reg_snapshot(const Registry *registry, Link *out) {
    for (int i = 0; i < registry->count; ++i) out[i] = registry->links[i];
    qsort(out, (size_t)registry->count, sizeof(Link), compare_seq);
    return registry->count;
}

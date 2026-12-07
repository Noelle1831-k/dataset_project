#include "common.h"

static int compare_sid(const void *left, const void *right)
{
    const Segment *a = (const Segment *)left;
    const Segment *b = (const Segment *)right;
    return strcmp(a->sid, b->sid);
}

void reg_init(Registry *registry)
{
    registry->count = 0;
    registry->next_seq = 0;
}

int64_t reg_allocate_seq(Registry *registry)
{
    const int64_t value = registry->next_seq;
    registry->next_seq += 1;
    return value;
}

StatusCode reg_add(Registry *registry, const Segment *segment)
{
    if (reg_contains(registry, segment->sid)) {
        return ST_DUPLICATE;
    }
    if (registry->count >= MAX_SEGMENTS) {
        return ST_STATE;
    }
    registry->items[registry->count] = *segment;
    registry->count += 1;
    return ST_OK;
}

StatusCode reg_get(const Registry *registry, const char *sid, Segment **out)
{
    int i;
    for (i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].sid, sid) == 0) {
            *out = (Segment *)&registry->items[i];
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

StatusCode reg_drop(Registry *registry, const char *sid)
{
    int i;
    for (i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].sid, sid) == 0) {
            if (i + 1 < registry->count) {
                memmove(&registry->items[i], &registry->items[i + 1],
                        (size_t)(registry->count - i - 1) * sizeof(Segment));
            }
            registry->count -= 1;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

StatusCode reg_restore(Registry *registry, const Segment *segment)
{
    int i;
    for (i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].sid, segment->sid) == 0) {
            registry->items[i] = *segment;
            return ST_OK;
        }
    }
    if (registry->count >= MAX_SEGMENTS) {
        return ST_STATE;
    }
    registry->items[registry->count] = *segment;
    registry->count += 1;
    return ST_OK;
}

bool reg_contains(const Registry *registry, const char *sid)
{
    int i;
    for (i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].sid, sid) == 0) {
            return true;
        }
    }
    return false;
}

int reg_values(const Registry *registry, Segment *out, int capacity)
{
    int i;
    const int count = registry->count < capacity ? registry->count : capacity;
    for (i = 0; i < count; ++i) {
        out[i] = registry->items[i];
    }
    qsort(out, (size_t)count, sizeof(Segment), compare_sid);
    return count;
}

int reg_count(const Registry *registry)
{
    return registry->count;
}

int64_t reg_total_volume(const Registry *registry)
{
    int64_t total = 0;
    int i;
    for (i = 0; i < registry->count; ++i) {
        total += registry->items[i].volume_vph;
    }
    return total;
}

int64_t reg_total_capacity(const Registry *registry)
{
    int64_t total = 0;
    int i;
    for (i = 0; i < registry->count; ++i) {
        total += registry->items[i].capacity_vph;
    }
    return total;
}

int64_t reg_open_count(const Registry *registry)
{
    int64_t total = 0;
    int i;
    for (i = 0; i < registry->count; ++i) {
        if (registry->items[i].status == 0) {
            total += 1;
        }
    }
    return total;
}

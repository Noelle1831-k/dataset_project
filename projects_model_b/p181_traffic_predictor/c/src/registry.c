#include "common.h"

static int segment_id_order(const void *left, const void *right)
{
    const Segment *a = (const Segment *)left;
    const Segment *b = (const Segment *)right;
    return strcmp(a->id, b->id);
}

bool reg_add(Registry *registry, const Segment *segment)
{
    if (reg_lookup(registry, segment->id) != NULL) {
        return false;
    }
    if (registry->count >= MAX_SEGMENTS) {
        return false;
    }
    registry->items[registry->count] = *segment;
    registry->count++;
    return true;
}

Segment *reg_lookup(Registry *registry, const char *id)
{
    for (int i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].id, id) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

bool reg_remove(Registry *registry, const char *id)
{
    for (int i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].id, id) == 0) {
            for (int j = i; j + 1 < registry->count; j++) {
                registry->items[j] = registry->items[j + 1];
            }
            registry->count--;
            return true;
        }
    }
    return false;
}

int reg_count(const Registry *registry)
{
    return registry->count;
}

int reg_open_count(const Registry *registry)
{
    int total = 0;
    for (int i = 0; i < registry->count; i++) {
        if (!registry->items[i].closed) {
            total++;
        }
    }
    return total;
}

int reg_snapshot(const Registry *registry, Segment *out, int cap)
{
    int count = registry->count < cap ? registry->count : cap;
    for (int i = 0; i < count; i++) {
        out[i] = registry->items[i];
    }
    qsort(out, (size_t)count, sizeof(Segment), segment_id_order);
    return count;
}

int reg_open_segments(const Registry *registry, Segment *out, int cap)
{
    int count = 0;
    for (int i = 0; i < registry->count && count < cap; i++) {
        if (!registry->items[i].closed) {
            out[count] = registry->items[i];
            count++;
        }
    }
    qsort(out, (size_t)count, sizeof(Segment), segment_id_order);
    return count;
}

int reg_in_corridor(const Registry *registry, const char *corridor,
                    Segment *out, int cap)
{
    int count = 0;
    for (int i = 0; i < registry->count && count < cap; i++) {
        if (strcmp(registry->items[i].corridor, corridor) == 0) {
            out[count] = registry->items[i];
            count++;
        }
    }
    qsort(out, (size_t)count, sizeof(Segment), segment_id_order);
    return count;
}

void reg_restore(Registry *registry, const Segment *rows, int count)
{
    registry->count = count;
    for (int i = 0; i < count; i++) {
        registry->items[i] = rows[i];
    }
}
